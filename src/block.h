#pragma once
#include "mesh.h"
#include <vector>
class Block {
        public:
                Mesh mesh;
                std::vector<float> data;
                std::vector<float> pos;
                std::vector<float> colors;
                Block(
                                float size,
                                const std::vector<float> &center,
                                const std::vector<float> &colors
                                );
                void draw();
};
