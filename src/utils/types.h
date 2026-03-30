#pragma once

#include <glm/vec3.hpp>
#include <vector>

struct MeshData {
    std::vector<float> vbo;
    std::vector<unsigned int> ebo;
};

enum class Direction:uint8_t {
    /**
     * If x, y, z are OpenGL axis:
     * Positive z points toward South
     * Positive y points toward Top 
     * Positive x points toward East
     */
    South,
    North,
    East,
    West,
    Top,
    Bottom
};

struct UV {
    float U, V;
};

struct Color {
    float R, G, B;
    float A = 1.0f;
};


