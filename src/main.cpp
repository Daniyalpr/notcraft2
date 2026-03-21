#include "config.h"
#include "mesh.h"
#include "camera.h"
#include "block.h"
#include "text.h"
#include "utils/color_utils.h"
#include "shaders/vShader.h"
#include "shaders/fragShader.h"
#include "geometry.h"
#include "colors.h"

#include <GL/glew.h>
#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <GLFW/glfw3.h>
#include <iostream>
#include <vector>

bool debug_mode = true;
// delta time
float delta_time = 0.f;

const float sensivity = 2.f;
const float cam_speed = 3.f;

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
		camera.camPos.y += cam_speed * delta_time;
	}
	if(glfwGetKey(window, GLFW_KEY_LEFT_CONTROL) == GLFW_PRESS){
		camera.camPos.y -= cam_speed * delta_time;
	}
	if(glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS){
		camera.camPos += cam_speed * delta_time * camera.camFront;
	}
	if(glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS){
		camera.camPos -= cam_speed * delta_time * camera.camFront;
	}
	if(glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS){
		camera.camPos -= cam_speed * delta_time * right_vec;
	}
	if(glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS){
		camera.camPos += cam_speed * delta_time * right_vec;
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

	yaw += static_cast<float>(xoffset) * sensivity * delta_time;
	pitch -= static_cast<float>(yoffset) * sensivity * delta_time;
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
	if(!glfwInit()){
		std::cout << "Failed to launch glfw!" << std::endl;
		return -1;
	}

	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

	GLFWwindow* window = glfwCreateWindow(config::screenW, config::screenH, "Hello, world", NULL, NULL);
	if(!window){
		std::cout << "Failed to create window!" << std::endl;
		return -1;
	}

	glfwMakeContextCurrent(window);
	glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

	std::cout << "OpenGL version: " << glGetString(GL_VERSION) << std::endl;
	glewExperimental = GL_TRUE;
	GLenum err = glewInit();

	glViewport(0, 0, config::screenW, config::screenH);
	glClearColor(0.47f, 0.65f, 1.f, 1.0f);

	std::vector<float> col1 = FlattenColors({WHITE, RED, GREEN, BLUE});
	std::vector<float> col2 = FlattenColors({BLACK, WHITE, BLACK, BLUE});
	std::vector<float> col3 = FlattenColors({GREEN, GREEN, BROWN, BROWN});

	Block block1 = Block(config::blockSize, {0.f, 1.f, 2.f}, col1);
	Block block2 = Block(config::blockSize, {0.f, 0.f, 2.f}, col1);
	Block block3 = Block(config::blockSize, {0.f, 1.f + .3f + .01f, 2.f}, col2);
	Block block4 = Block(config::blockSize, {0.f, 1.f, 3.f}, col3);

	// Loading shaders
	unsigned int vertexShader = glCreateShader(GL_VERTEX_SHADER);
	glShaderSource(vertexShader, 1, &vertexShaderSource, NULL);
	glCompileShader(vertexShader);

	unsigned int fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
	glShaderSource(fragmentShader, 1, &fragmentShaderSource, NULL);
	glCompileShader(fragmentShader);

	unsigned int shaderProgram = glCreateProgram();
	glAttachShader(shaderProgram, vertexShader);
	glAttachShader(shaderProgram, fragmentShader);
	glLinkProgram(shaderProgram);

	glDeleteShader(vertexShader);
	glDeleteShader(fragmentShader);

	unsigned int modelLoc = glGetUniformLocation(shaderProgram, "model");
	unsigned int viewLoc = glGetUniformLocation(shaderProgram, "view");
	unsigned int projLoc = glGetUniformLocation(shaderProgram, "projection");

	// Game objects
	Camera camera = Camera();
	glfwSetWindowUserPointer(window, &camera);
	// Keyboard input
	glfwSetKeyCallback(window, key_callback);
	// Mouse inputs
	glfwSetCursorPosCallback(window, mouse_callback);
	glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

	glEnable(GL_DEPTH_TEST);

	float last_frame = 0.f;
	int fps = 0;
	while(!glfwWindowShouldClose(window)){
		float current_frame = glfwGetTime();
		delta_time = current_frame - last_frame;
		last_frame = current_frame;
		fps = 60 / delta_time;

		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
		glfwPollEvents();
		process_input(window, camera);

		camera.update_model_mat();
		camera.update_view_mat();

		glUseProgram(shaderProgram);
		// Pass uniforms
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(camera.modelMat));
		glUniformMatrix4fv(viewLoc, 1, GL_FALSE, glm::value_ptr(camera.viewMat));
		glUniformMatrix4fv(projLoc, 1, GL_FALSE, glm::value_ptr(camera.projectionMat));

		block1.draw();
		block2.draw();
		block3.draw();
		block4.draw();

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

		glfwSwapBuffers(window);
	}
	glfwTerminate();
	return 0;
}
