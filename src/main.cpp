#include "mesh.h"
#include "utils/color_utils.h"
#include "geometry.h"
#include "colors.h"
#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include <vector>
const int W = 800;
const int H = 600;

//shader
const char* vertexShaderSource = R"(
#version 330 core
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aColor;

out vec3 fragColor;
void main(){
	gl_Position = vec4(aPos, 1.0f);
	fragColor = aColor;

})";

const char* fragmentShaderSource = R"(
#version 330 core
out vec4 FragColor;
in vec3 fragColor;
void main()
{
    FragColor = vec4(fragColor, 1.0f);
}
)";

void framebuffer_size_callback(GLFWwindow* window, int width, int height){
	glViewport(0, 0, width, height);
}
int main(){

	if(!glfwInit()){
		std::cout << "Failed to launch glfw!" << std::endl;
		return -1;
	}
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

	GLFWwindow* window = glfwCreateWindow(W, H, "Hello, world", NULL, NULL);
	if(!window){
		std::cout << "Failed to create window!" << std::endl;
		return -1;
	}

	glfwMakeContextCurrent(window);
	glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

	std::cout << "OpenGL version: " << glGetString(GL_VERSION) << std::endl;
	glewExperimental = GL_TRUE;
	GLenum err = glewInit();

	glViewport(0, 0, W, H);
	glClearColor(0.0f, 0.0f, 0.0f, 1.0f);

	Mesh mesh = Mesh();
	std::vector<float> col = FlattenColors({WHITE, WHITE, WHITE, RED, BLUE, GREEN});
	std::vector<float> square1 = square(.3f, {0.f, 0.f, 0.f}, col);
	std::vector<float> square2 = square(.3f, {-0.5f, 0.f, 0.f}, col);
	mesh.write(square1);
	//shaders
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

	while(!glfwWindowShouldClose(window)){
		glClear(GL_COLOR_BUFFER_BIT);
		glfwPollEvents();

		glUseProgram(shaderProgram);
		mesh.draw();
		glfwSwapBuffers(window);
	}
	glfwTerminate();
	return 0;
}
