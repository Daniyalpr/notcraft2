#pragma once

#include <vector>

struct Position {
    float x, y, z;
};

struct MeshData {
    std::vector<float> vertices;
    std::vector<unsigned int> indices;
};

struct Color {
    float R, G, B;
    float A = 1.0f;
};


