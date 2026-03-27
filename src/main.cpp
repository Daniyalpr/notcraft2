#include "engine/window/config.h"
#include "engine/window/window.h"
#include "engine/graphics/renderer.h"
#include "engine/graphics/mesh.h"
#include "engine/graphics/text/text.h"
#include "engine/graphics/shaders/shader.h"
#include "engine/graphics/texture/texture.h"
#include "engine/camera.h"
#include "voxel/chunk/chunk.h"
#include "voxel/generation/world.h"
#include "voxel/block/block.h"
#include "utils/geometry.h"
#include "utils/color_dtype.h"

#include <GL/glew.h>
#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <GLFW/glfw3.h>
#include <iostream>
#include <vector>
#include <ctime>

bool debug_mode = true;
// delta time
float deltaTime = 0.f;

const float sensivity = 2.f;
const float cam_speed = 8.f;

void framebuffer_size_callback(GLFWwindow* window, int width, int height){
	glViewport(0, 0, width, height);
}

void key_callback(GLFWwindow *window, int key, int scancode, int action, int mods){
	if(key == GLFW_KEY_F9 && action == GLFW_PRESS){
		debug_mode = !debug_mode;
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
	(*camera).camFront = glm::normalize(front);
	lastX = xpos;
	lastY = ypos;
}

int main(){
	Window win{windowConf};

	Shader shader{"../src/engine/graphics/shaders/vertex.glsl", "../src/engine/graphics/shaders/fragment.glsl"};
	Texture tex1{"../src/voxel/assets/textures/texture_atlas_256.png"};
	Renderer rend{&shader, &tex1, "ourTexture"};

	// Game objects
	Camera camera{{0, 80, 0}};

	ChunkManager chunkMan{&camera};

	glfwSetWindowUserPointer(win.window, &camera);

	// Keyboard input
	glfwSetKeyCallback(win.window, key_callback);
	// Mouse inputs
	glfwSetCursorPosCallback(win.window, mouse_callback);
	glfwSetInputMode(win.window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

	glEnable(GL_DEPTH_TEST);

	float lastFrame = 0.f;
	int fps = 0;

        glm::mat4 projectionMat = glm::mat4(1.0f);
        projectionMat = glm::perspective(
			glm::radians(45.0f), 
			(float)windowConf.width/(float)windowConf.height,
		       	0.1f, 
			100.f);

	shader.use();
	shader.setMat4("projection", glm::value_ptr(projectionMat), false);
	
	while(!glfwWindowShouldClose(win.window)){
		float current_frame = glfwGetTime();
		deltaTime = current_frame - lastFrame;
		lastFrame = current_frame;
		fps = 1 / deltaTime;

		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
		glfwPollEvents();
		process_input(win.window, camera);

		// Pass uniforms
		shader.use();
		camera.update_view_mat();
		shader.setMat4("view", glm::value_ptr(camera.viewMat), false);
		
		shader.use();
		glActiveTexture(GL_TEXTURE0);
		glBindTexture(GL_TEXTURE_2D, tex1.textureID);
		chunkMan.draw();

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
	glfwTerminate();
	return 0;
}
