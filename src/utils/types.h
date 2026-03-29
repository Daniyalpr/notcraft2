#pragma once

#include <glm/vec3.hpp>
#include <vector>

struct MeshData {
    std::vector<float> vbo;
    std::vector<unsigned int> ebo;
};

struct ChunkMesh {
	MeshData mesh;
	glm::ivec3 position;
	float distance;
};

struct Color {
    float R, G, B;
    float A = 1.0f;
};


