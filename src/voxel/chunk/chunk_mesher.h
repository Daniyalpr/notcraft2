#pragma once

#include "voxel/chunk/chunk.h"
#include "utils/types.h"

class ChunkMesher {
    private:
        static void appendFaceData(std::vector<float> &buffer, Direction face, BlockType blockID, glm::ivec3 blockPosition);
    public:
        ChunkMesher() = default;
        static void build(const Chunk &chunk, MeshData &buffer);
};
