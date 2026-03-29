#include "text.h"
#include "engine/window/config.h"
#include "engine/graphics/shaders/textShaders.h"

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <stb/stb_easy_font.h>
#include <GL/glew.h>
#include <vector>
#include <string>

Text::Text(std::string text, float xpos, float ypos, float width, float height){
        std::vector<char> buffer(64000);
        this->num_quads = stb_easy_font_print(xpos, ypos, (char*)text.c_str(), NULL, buffer.data(), buffer.size());
	    this->text = text;
        std::vector<unsigned int> indices(num_quads * 6);
        for(int i = 0; i < num_quads; i++){
                indices[6 * i + 0] = 4 * i + 0;
                indices[6 * i + 1] = 4 * i + 1;
                indices[6 * i + 2] = 4 * i + 2;
                indices[6 * i + 3] = 4 * i + 0;
                indices[6 * i + 4] = 4 * i + 2;
                indices[6 * i + 5] = 4 * i + 3;
        }

	glGenVertexArrays(1, &VAO);
	glGenBuffers(1, &VBO);
    glGenBuffers(1, &EBO);
	glBindVertexArray(VAO);
	glBindBuffer(GL_ARRAY_BUFFER, VBO);
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);

	glVertexAttribPointer(0, 3, GL_FLOAT, GL_TRUE, 16, (void*)0);
	glEnableVertexAttribArray(0);
	glVertexAttribPointer(1, 4, GL_FLOAT, GL_TRUE, 16, (void*)12);
	glEnableVertexAttribArray(1);

	glBufferData(GL_ARRAY_BUFFER, buffer.size() * 1, buffer.data(), GL_STATIC_DRAW);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(unsigned int), indices.data(), GL_STATIC_DRAW);

	this->shader = build_shader();

	unsigned int projLoc = glGetUniformLocation(shader, "projection");
	unsigned int modelLoc = glGetUniformLocation(shader, "model");

	// Create projection matrix
	glm::mat4 projectionMat = glm::ortho(
			0.f, (float)windowConf.width, (float)windowConf.height, 0.f
		  );
	glm::mat4 modelMat = glm::mat4(1.0f);
	modelMat = glm::scale(modelMat, glm::vec3(width, height, 1.f));
	glUseProgram(this->shader);
       	glUniformMatrix4fv(projLoc, 1, GL_FALSE, glm::value_ptr(projectionMat));
       	glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(modelMat));
}

unsigned int Text::build_shader(){
    unsigned int vertexShader = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertexShader, 1, &textVertexShaderSource, NULL);
    glCompileShader(vertexShader);
	GLint success;
	glGetShaderiv(vertexShader, GL_COMPILE_STATUS, &success);

    unsigned int fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragmentShader, 1, &textFragmentShaderSource, NULL);
    glCompileShader(fragmentShader);
	glGetShaderiv(fragmentShader, GL_COMPILE_STATUS, &success);

    unsigned int shaderProgram = glCreateProgram();
    glAttachShader(shaderProgram, vertexShader);
    glAttachShader(shaderProgram, fragmentShader);
    glLinkProgram(shaderProgram);
	glGetProgramiv(shaderProgram, GL_LINK_STATUS, &success);

	glDeleteShader(vertexShader);
	glDeleteShader(fragmentShader);
	return shaderProgram;
}
void Text::draw(){
	glUseProgram(this->shader);
	glBindVertexArray(VAO);
	glDrawElements(GL_TRIANGLES, this->num_quads * 6, GL_UNSIGNED_INT, 0);
}
Text::~Text(){
	glDeleteVertexArrays(1, &VAO);
	glDeleteBuffers(1, &VBO);
	glDeleteBuffers(1, &EBO);
};
