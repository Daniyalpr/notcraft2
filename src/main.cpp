#include "engine/window/config.h"
#include "engine/window/window.h"
#include "engine/graphics/renderer.h"
#include "engine/graphics/text/text.h"
#include "engine/graphics/shaders/shader.h"
#include "engine/graphics/texture/texture.h"
#include "engine/thread/mesh_queue.h"
#include "engine/camera.h"
#include "voxel/chunk/chunk.h"
#include "voxel/generation/world.h"
#include "voxel/block/block.h"
#include "utils/geometry.h"
#include "utils/color_dtype.h"
#include "utils/mesh_dtype.h"

#include <GL/glew.h>
#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <GLFW/glfw3.h>

#include <iostream>
#include <unordered_map>
#include <mutex>
#include <thread>
#include <atomic>
#include <vector>
#include <ctime>

bool debug_mode = true;
bool running = true;
float deltaTime = 0.f;

const float sensivity = 2.f;
const float cam_speed = 8.f;

void framebuffer_size_callback(GLFWwindow* window, int width, int height){
	glViewport(0, 0, width, height);
}

void key_callback(GLFWwindow *window, int key, int scancode, int action, int mods){
	if(key == GLFW_KEY_F9 && action == GLFW_PRESS){
		debug_mode = !debug_mode;
	}else if(key == GLFW_KEY_ESCAPE && action == GLFW_PRESS){
        running = false;
	}
}
void process_input(GLFWwindow *window, Camera &camera){
	glm::vec3 right_vec = glm::normalize(glm::cross(camera.camFront, glm::vec3(0.f, 1.f, 0.f)));
	if(glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS){
		camera.camPos.y += cam_speed * deltaTime;
	}
	if(glfwGetKey(window, GLFW_KEY_LEFT_CONTROL) == GLFW_PRESS){
		camera.camPos.y -= cam_speed * deltaTime;
	}
	if(glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS){
		camera.camPos += cam_speed * deltaTime * camera.camFront;
	}
	if(glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS){
		camera.camPos -= cam_speed * deltaTime * camera.camFront;
	}
	if(glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS){
		camera.camPos -= cam_speed * deltaTime * right_vec;
	}
	if(glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS){
		camera.camPos += cam_speed * deltaTime * right_vec;
	}
}

float yaw = -90.f, pitch = 0;
bool mouse_moved = false;
double lastX, lastY;
void mouse_callback(GLFWwindow *window, double xpos, double ypos){
	if(!mouse_moved){
		lastX = xpos;
		lastY = ypos;
		mouse_moved = true;
		return ;
	}
	Camera* camera = static_cast<Camera*>(glfwGetWindowUserPointer(window));
	double xoffset = xpos - lastX;
	double yoffset = ypos - lastY;

	yaw += static_cast<float>(xoffset) * sensivity * deltaTime;
	pitch -= static_cast<float>(yoffset) * sensivity * deltaTime;
	if(pitch > 89.f) pitch = 89.f;
	if(pitch < -89.f) pitch = -89.f;

	glm::vec3 front;
	front.x = glm::cos(glm::radians(yaw)) * glm::cos(glm::radians(pitch));
	front.y = glm::sin(glm::radians(pitch));
	front.z = glm::sin(glm::radians(yaw)) * glm::cos(glm::radians(pitch));
	camera->camFront = glm::normalize(front);
	lastX = xpos;
	lastY = ypos;
}

ChunkGenerator chunkGen{};
MeshQueue meshQueue;

std::atomic<bool> stopThread = false;
void updateChunks(){
    while(true){
	    if(stopThread) return;
	    while(!chunkGen.newChunks.empty()){
	    	std::vector<float> vertices;
	    	std::vector<unsigned int> indices;

	    	std::pair<int, int> pos = chunkGen.newChunks.front();

	    	int numFaces = chunkGen.chunks.at(pos)->getVerticesData(vertices);
	    	chunkGen.chunks.at(pos)->getIndicesData(indices, numFaces);

	    	MeshData meshData{std::move(vertices), std::move(indices)};
	    	meshQueue.push(std::move(meshData));

	    	chunkGen.newChunks.pop();
	    }
    }
}

int main(){
	Window win{windowConf};

	Shader shader{"../src/engine/graphics/shaders/vertex.glsl", "../src/engine/graphics/shaders/fragment.glsl"};
	Texture tex1{"../src/voxel/assets/textures/texture_atlas_256.png"};
	Renderer renderer{&shader, &tex1, "ourTexture"};

	Camera camera{{0, 80, 0}};

	glfwSetWindowUserPointer(win.window, &camera);

	glfwSetKeyCallback(win.window, key_callback);
	// Mouse inputs
	glfwSetCursorPosCallback(win.window, mouse_callback);
	glfwSetInputMode(win.window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

	glEnable(GL_DEPTH_TEST);

	float lastFrame = 0.f;
	int fps = 0;

    	glm::mat4 projectionMat = glm::mat4(1.0f);
    	projectionMat = glm::perspective(glm::radians(45.0f),(float)windowConf.width/(float)windowConf.height, 0.1f, 100.f);

	shader.use();
	shader.setMat4("projection", glm::value_ptr(projectionMat), false);

	std::thread chunkThread{updateChunks};

    	struct ChunkBufferData {
        	unsigned int VAO, VBO, EBO;
        	unsigned int numIndices;
   	};
    	std::vector<ChunkBufferData> availableChunks;
	while(running && !glfwWindowShouldClose(win.window)){
		float current_frame = glfwGetTime();
		deltaTime = current_frame - lastFrame;
		lastFrame = current_frame;
		fps = 1 / deltaTime;

		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
		glfwPollEvents();
		process_input(win.window, camera);

		shader.use();
		camera.update_view_mat();
		shader.setMat4("view", glm::value_ptr(camera.viewMat), false);

		int chunkGenerated = 0;
		while(chunkGenerated < 2 && !meshQueue.empty()){
            		unsigned int VAO, VBO, EBO;

            		glGenVertexArrays(1, &VAO);
			glGenBuffers(1, &VBO);
			glGenBuffers(1, &EBO);

			glBindVertexArray(VAO);
			glBindBuffer(GL_ARRAY_BUFFER, VBO);
			glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);

			MeshData meshData;
            		if(!meshQueue.tryPop(meshData)) break;

            		unsigned int numIndices = meshData.indices.size();

			glBufferData(GL_ARRAY_BUFFER, meshData.vertices.size() * sizeof(float),
				       	meshData.vertices.data(), GL_STATIC_DRAW);
			glBufferData(GL_ELEMENT_ARRAY_BUFFER, numIndices * sizeof(unsigned int),
				       	meshData.indices.data(), GL_STATIC_DRAW);

			glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)0);
            		glEnableVertexAttribArray(0);
            		glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(3*sizeof(float)));
            		glEnableVertexAttribArray(1);

            		availableChunks.push_back(ChunkBufferData{VAO, VBO, EBO, numIndices});
			chunkGenerated++;
		}
        	for(ChunkBufferData chunk : availableChunks){
            		renderer.render(chunk.VAO, chunk.numIndices);
        	}

		if(debug_mode){
			float left_padding = 20.f;
			Text fps_text = Text("fps: " + std::to_string(fps), left_padding, 20.f, 2.f, 2.f);
			fps_text.draw();

			std::string txt1 = "Cam Pos: x: " + std::to_string(camera.camPos.x) + 
				" y: " + std::to_string(camera.camPos.y) + 
				" z: " + std::to_string(camera.camPos.z);
			Text text1_obj = Text(txt1 , left_padding, 40.f, 2.f, 2.f);
			text1_obj.draw();

			std::string txt2 = "Cam Front: x: " + std::to_string(camera.camFront.x) + 
				" y: " + std::to_string(camera.camFront.y) + 
				" z: " + std::to_string(camera.camFront.z);
			Text text2_obj = Text(txt2 , left_padding, 60.f, 2.f, 2.f);
			text2_obj.draw();
		}

		glfwSwapBuffers(win.window);

	}
    	stopThread = true;
	chunkThread.join();
	for(auto &chunk : availableChunks){
		glDeleteVertexArrays(1, &chunk.VAO);
		glDeleteBuffers(1, &chunk.VBO);
		glDeleteBuffers(1, &chunk.EBO);
	}
	glfwTerminate();
	std::cout << "Game Stopped!" << std::endl;
	return 0;
}
