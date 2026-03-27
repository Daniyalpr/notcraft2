#include "shader.h"

#include "utils/file_utils.h"

#include <GL/glew.h>

#include <string>
#include <iostream>

Shader::Shader(std::string vertShaderPath, std::string fragShaderPath){
	std::string vertShaderSourceStr = readFile(vertShaderPath);
	std::string fragShaderSourceStr = readFile(fragShaderPath);

	const char* vertShaderSource = vertShaderSourceStr.c_str(); // OpenGL expects const char **
	const char* fragShaderSource = fragShaderSourceStr.c_str();


        GLint success;
        unsigned int vertexShader = glCreateShader(GL_VERTEX_SHADER);
        glShaderSource(vertexShader, 1, &vertShaderSource, NULL);
        glCompileShader(vertexShader);

        glGetShaderiv(vertexShader, GL_COMPILE_STATUS, &success);
        if(!success){
                std::cerr << "Couldn't build vertex shader\n";
        }

        unsigned int fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
        glShaderSource(fragmentShader, 1, &fragShaderSource, NULL);
        glCompileShader(fragmentShader);


        glGetShaderiv(fragmentShader, GL_COMPILE_STATUS, &success);
        if(!success){
                std::cerr << "Couln't build frag shader\n";
        }

        shaderID = glCreateProgram();

        glAttachShader(shaderID, vertexShader);
        glAttachShader(shaderID, fragmentShader);
        glLinkProgram(shaderID);

        glGetProgramiv(shaderID, GL_LINK_STATUS, &success);
        if(!success){
                std::cerr << "Couln't link the shader\n";
        }

        glDeleteShader(vertexShader);
        glDeleteShader(fragmentShader);

        glUseProgram(shaderID);

}
Shader::~Shader(){ 
	glDeleteProgram(shaderID);
}
void Shader::use(){
	glUseProgram(shaderID);
}

void Shader::tryAddUniform(std::string &uniformName){
	if(uniforms.find(uniformName) == uniforms.end()){
		this->use();
		unsigned int uniformLoc = glGetUniformLocation(shaderID, uniformName.c_str());
		uniforms.emplace(uniformName, uniformLoc);
	}

}
void Shader::setMat4(std::string uniformName, const float *mat, bool normalize){
	tryAddUniform(uniformName);
	glUniformMatrix4fv(uniforms.at(uniformName), 1, normalize, mat);
}
void Shader::setInt(std::string uniformName, int data){
	tryAddUniform(uniformName);
	glUniform1i(uniforms.at(uniformName), data);
}
