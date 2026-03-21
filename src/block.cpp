#include "block.h"
#include "mesh.h"
#include <vector>
Block::Block(
                float size,
                const std::vector<float> &center,
                const std::vector<float> &colors
                )
{
        this->pos = center;
        this->colors = colors;

        float left = center[0] - size/2;
        float right = center[0] + size/2;
        float top = center[1] + size/2;
        float bottom = center[1] - size/2;
        float front = center[2] + size/2;
        float back = center[2] - size/2;

        data.insert(data.end(),{
                // Front
                left, bottom, front, colors[0], colors[1], colors[2],
                right, bottom, front, colors[3], colors[4], colors[5],
                right, top, front, colors[6], colors[7], colors[8],
                left, top, front, colors[9], colors[10], colors[11],

                // Right
                right, bottom, front, colors[0], colors[1], colors[2],
                right, bottom, back, colors[3], colors[4], colors[5],
                right, top, back, colors[6], colors[7], colors[8],
                right, top, front, colors[9], colors[10], colors[11],

                // Back 
                left, bottom, back, colors[0], colors[1], colors[2],
                right, bottom, back, colors[3], colors[4], colors[5],
                right, top, back, colors[6], colors[7], colors[8],
                left, top, back, colors[9], colors[10], colors[11],

                // Left
                left, bottom, front, colors[0], colors[1], colors[2],
                left, bottom, back, colors[3], colors[4], colors[5],
                left, top, back, colors[6], colors[7], colors[8],
                left, top, front, colors[9], colors[10], colors[11],

                // Up
                left, top, front, colors[0], colors[1], colors[2],
                left, top, back, colors[3], colors[4], colors[5],
                right, top, back, colors[6], colors[7], colors[8],
                right, top, front, colors[9], colors[10], colors[11],

                // Bottom
                left, bottom, front, colors[0], colors[1], colors[2],
                left, bottom, back, colors[3], colors[4], colors[5],
                right, bottom, back, colors[6], colors[7], colors[8],
                right, bottom, front, colors[9], colors[10], colors[11]

        });

        this->mesh = Mesh();
        this->mesh.write(data.size() * sizeof(float), data.data(), 6);

}
void Block::draw(){
        this->mesh.draw();
}

