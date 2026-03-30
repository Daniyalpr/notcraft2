#pragma once

#include "voxel/chunk/chunk.h"
#include "utils/types.h"

class ChunkMesher {
    private:
        void appendFaceData(std::vector<float> &vboBuffer, std::vector<unsigned int> &eboBuffer, int numFaces, Direction face, BlockType blockID, glm::ivec3 blockPosition, const Chunk &chunk);
        std::array<float, 4> smoothLight(const Chunk &chunk, Direction surface, glm::ivec3 blockPos);
        float calcVertexLight(bool side1, bool corner, bool side2);
    public:
        ChunkMesher() = default;
        void build(const Chunk &chunk, MeshData &buffer);
};
