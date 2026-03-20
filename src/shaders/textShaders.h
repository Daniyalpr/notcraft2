#pragma once
inline const char* textVertexShaderSource = R"(
#version 330 core
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec4 aColor;

uniform mat4 projection;
uniform mat4 model;

out vec4 fragColor;
void main(){
	gl_Position = projection * model * vec4(aPos, 1.0f);
	fragColor = aColor;
}
)";

inline const char* textFragmentShaderSource = R"(
#version 330 core
out vec4 FragColor;
in vec4 fragColor;
void main(){
	FragColor = vec4(1.0f, 1.0f, 1.0f, 1.0f);
}
)";
