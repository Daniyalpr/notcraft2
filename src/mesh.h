#pragma once
#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <vector>
class Mesh {
	/**
	 * The Mesh class is for rendering squares.
	 */
	private:
		GLuint VBO, VAO, EBO;
		int data_size;
		int num_indices;
	public:
		Mesh();
		void draw();
		void write(int size, void* data_ptr, int num_squares);
};
