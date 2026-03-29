#pragma once

#include <glm/vec3.hpp>
#include <vector>

struct MeshData {
    std::vector<float> vertices;
    std::vector<unsigned int> indices;
};

struct ChunkMesh {
	MeshData mesh;
	glm::ivec3 position;
};

struct Color {
    float R, G, B;
    float A = 1.0f;
};


