#include "renderer.h"

#include "engine/graphics/texture/texture.h"
#include "engine/graphics/shaders/shader.h"

#include <GL/glew.h>

Renderer::Renderer(Shader *shader, Texture *texture, std::string textureUniform){
	this->texture = texture;
	this->shader = shader;

	shader->use();
	shader->setInt(textureUniform, 0);
}

void Renderer::render(unsigned int VAO, unsigned int numIndices){
	/**
	 * Draws triangle.
	 * Expects using EBO with zero start offset.
	 */
	shader->use();

	glActiveTexture(GL_TEXTURE0);
       	glBindTexture(GL_TEXTURE_2D, texture->textureID);

	glBindVertexArray(VAO);
	glDrawElements(GL_TRIANGLES, numIndices, GL_UNSIGNED_INT, 0);
}
