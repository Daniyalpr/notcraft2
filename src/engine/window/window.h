#pragma once
#include "engine/window/config.h"

#include <GL/glew.h>
#include <GLFW/glfw3.h>

class Window {
	public:
		GLFWwindow *window;
		Window(WindowConfig windowConfig);
};
