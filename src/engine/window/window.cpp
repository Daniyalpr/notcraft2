#include "window.h"

#include <GLFW/glfw3.h>
#include <GL/glew.h>

#include <iostream>

void frameBufferSizeCallback(GLFWwindow* window, int width, int height){
        glViewport(0, 0, width, height);
}

Window::Window(WindowConfig windowConfig) : config(windowConfig){

	if(!glfwInit()){
                std::cerr << "Failed to launch glfw!" << std::endl;
        }

        glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
        glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
        glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

        this->pointer = glfwCreateWindow(config.width, config.height, config.title.c_str(), NULL, NULL);

        if(!pointer){
                std::cerr << "Failed to create pointer!" << std::endl;
        }

        glfwMakeContextCurrent(pointer);
        glfwSetFramebufferSizeCallback(pointer, frameBufferSizeCallback);

        std::cout << "OpenGL version: " << glGetString(GL_VERSION) << std::endl;
        glewExperimental = GL_TRUE;
        GLenum err = glewInit();

        glViewport(0, 0, config.width, config.height);
        glClearColor(config.backColor.R, config.backColor.G, config.backColor.B, config.backColor.A);

}
