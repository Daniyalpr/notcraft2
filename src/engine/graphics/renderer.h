#pragma once

#include "engine/graphics/texture/texture.h"
#include "engine/graphics/shaders/shader.h"
class Renderer {
	private:
		Texture *texture;
		Shader *shader;
	public:
        Renderer() = default;
		Renderer(Shader *shader, Texture *texture, std::string textureUniform);
		void render(unsigned int VAO, unsigned int numIndices);
};
