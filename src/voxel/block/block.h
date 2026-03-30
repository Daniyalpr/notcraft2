#pragma once

#include "utils/types.h"
#include "voxel/core/texture_info.h"

#include <cstdint>

enum BlockType : uint8_t {
    AIR = 0,
    GRASS = 1,
    DESERT_GRASS = 2,
    SNOW = 3,
    STONE = 4,
    GOLD= 5,
    DIAMOND = 6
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
    },
    Block{
        {2*textureStride, (textureNumber-1) * textureStride}, {3 * textureStride, (textureNumber-1) * textureStride}, DESERT_GRASS
    },
    Block{
        {4*textureStride, (textureNumber-1) * textureStride}, {4 * textureStride, (textureNumber-1) * textureStride}, DESERT_GRASS
    },
    Block{
        {5*textureStride, (textureNumber-1) * textureStride}, {5 * textureStride, (textureNumber-1) * textureStride},SNOW 
    },
    Block{
        {6*textureStride, (textureNumber-1) * textureStride}, {6 * textureStride, (textureNumber-1) * textureStride}, STONE 
    },
    Block{
        {7*textureStride, (textureNumber-1) * textureStride}, {7 * textureStride, (textureNumber-1) * textureStride}, GOLD
    },
    Block{
        {8*textureStride, (textureNumber-1) * textureStride}, {8 * textureStride, (textureNumber-1) * textureStride}, DIAMOND
    }
};
