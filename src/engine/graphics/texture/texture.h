#pragma once
#include <string>
#include <GL/glew.h>
class Texture {
	public:
		GLuint textureID = 0;
		Texture() = default;
		Texture(std::string texturePath);
		~Texture();
};
