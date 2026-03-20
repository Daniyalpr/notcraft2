#pragma once
#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <vector>
class Mesh {
	private:
		GLuint VBO, VAO;
		int size;
	public:
		Mesh();
		void draw();
		void write(int size, void* data_ptr);
};
