#pragma once
#include "engine/window/config.h"
#include "engine/graphics/shaders/textShaders.h"

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <stb/stb_easy_font.h>
#include <GL/glew.h>
#include <vector>
#include <string>

class Text{
	public:
		unsigned int VBO, VAO, EBO;
		unsigned int num_quads;
		unsigned int shader;
		std::string text;
		Text(std::string text, float xpos, float ypos, float width, float height);
		~Text();
		void draw();
		unsigned int build_shader();
};
