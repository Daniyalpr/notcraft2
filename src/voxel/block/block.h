#pragma once

#include "utils/types.h"
#include "voxel/core/texture_info.h"

#include <cstdint>

enum BlockType : uint8_t {
    AIR = 0,
    GRASS = 1,
};
struct Block {
    UV faceUV;
    UV topUV;
    UV bottomUV;
    BlockType blockType;
};

inline std::vector<Block> Blocks = {
    Block{
        {0.0f, 0.f}, {0.0f, 0.0f}, AIR
    },

    Block{
        {0.f, (textureNumber-1) * textureStride}, {textureStride, (textureNumber-1) * textureStride}, GRASS
    }
};
