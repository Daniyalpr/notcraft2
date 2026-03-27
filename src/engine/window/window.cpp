#include "window.h"

#include <GLFW/glfw3.h>
#include <GL/glew.h>

#include <iostream>

void frameBufferSizeCallback(GLFWwindow* window, int width, int height){
        glViewport(0, 0, width, height);
}

Window::Window(WindowConfig windowConfig){

	if(!glfwInit()){
                std::cerr << "Failed to launch glfw!" << std::endl;
        }

        glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
        glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
        glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

        this->window = glfwCreateWindow(windowConfig.width, windowConfig.height, windowConfig.title.c_str(), NULL, NULL);

        if(!window){
                std::cerr << "Failed to create window!" << std::endl;
        }

        glfwMakeContextCurrent(window);
        glfwSetFramebufferSizeCallback(window, frameBufferSizeCallback);

        std::cout << "OpenGL version: " << glGetString(GL_VERSION) << std::endl;
        glewExperimental = GL_TRUE;
        GLenum err = glewInit();

        glViewport(0, 0, windowConfig.width, windowConfig.height);
        glClearColor(windowConfig.backColor.R, windowConfig.backColor.G, windowConfig.backColor.B, windowConfig.backColor.A);

}
