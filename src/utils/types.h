#pragma once

#include <glm/vec3.hpp>
#include <vector>
#include <array>

struct MeshData {
    std::vector<float> vbo;
    std::vector<unsigned int> ebo;
};

enum class Direction:uint8_t {
    South = 0, // Positive z
    North = 1,
    East = 2, // Positive x
    West = 3,
    Top = 4, // Positive y
    Bottom = 5
};

inline std::array<glm::ivec3, 6> normals{{
    {0, 0, 1}, // South
    {0, 0, -1}, // North
    {1, 0, 0}, // East
    {-1, 0, 0}, // West
    {0, 1, 0}, // Top
    {0, -1, 0} // Bottom
}};

struct UV {
    float U, V;
};

struct Color {
    float R, G, B;
    float A = 1.0f;
};


