#pragma once
#include "engine/window/config.h"

#include <GL/glew.h>
#include <GLFW/glfw3.h>

class Window {
	public:
        WindowConfig config;
		GLFWwindow *pointer;
		Window(WindowConfig windowConfig);
};
