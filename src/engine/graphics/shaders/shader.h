#pragma once

#include <string>
#include <unordered_map>
class Shader{
	private:
		std::unordered_map<std::string, unsigned int> uniforms;
		void tryAddUniform(std::string &uniformName);
	public:
		unsigned int shaderID;
		Shader() = default;
		Shader(std::string vertShaderPath, std::string fragShaderPath);
		~Shader();
		void use();
		void setMat4(std::string unifromName, const float *mat, bool normalize);
		void setInt(std::string unifromName, int data);
};
