#include "chunk_mesher.h"

#include "utils/types.h"
#include "voxel/core/config.h"
#include "voxel/core/texture_info.h"

#include <cstdint>
#include <array>

void ChunkMesher::build(const Chunk &chunk, MeshData &mesh){
    int numFaces = 0;
    std::vector<float> vbo;
    std::vector<unsigned int> ebo;
    for(int i = 0; i < CHUNK_SIZE; i++){
        for(int j = 0; j < CHUNK_SIZE; j++){
            for(int k = 0; k < CHUNK_HEIGHT; k++){
                BlockType currentBlock = chunk.getBlock({i, k, j});
                if(currentBlock == AIR) continue;
                std::vector<Direction> face;

                int x = chunk.position.x * CHUNK_SIZE + i;
                int y = k;
                int z = chunk.position.z * CHUNK_SIZE + j;
                if(!chunk.isBlock({x+1, y, z})){
                    face.push_back(Direction::East);
                }
                if(!chunk.isBlock({x-1, y, z})){
                    face.push_back(Direction::West);
                }
                if(!chunk.isBlock({x, y+1, z})){
                    face.push_back(Direction::Top);
                }
                if(!chunk.isBlock({x, y-1, z})){
                    face.push_back(Direction::Bottom);
                }
                if(!chunk.isBlock({x, y, z+1})){
                    face.push_back(Direction::South);
                }
                if(!chunk.isBlock({x, y, z-1})){
                    face.push_back(Direction::North);
                }
                for(auto direction : face){
                    appendFaceData(vbo, ebo, numFaces, direction, currentBlock, {x, y, z}, chunk);
                    numFaces++;
                }
            }
        }
    }
    mesh = {std::move(vbo), std::move(ebo)};
}


void ChunkMesher::appendFaceData(std::vector<float> &vboBuffer, std::vector<unsigned int> &eboBuffer,int numFaces, Direction face, BlockType blockType, glm::ivec3 blockPosition, const Chunk &chunk){
    float left = blockPosition.x - BLOCK_SIZE/2;
    float right = blockPosition.x + BLOCK_SIZE/2;
    float top = blockPosition.y + BLOCK_SIZE/2;
    float bottom = blockPosition.y - BLOCK_SIZE/2;
    float front = blockPosition.z + BLOCK_SIZE/2;
    float back = blockPosition.z - BLOCK_SIZE/2;

    UV faceUV = Blocks[blockType].faceUV;
    UV topUV = Blocks[blockType].topUV;
    UV bottomUV = Blocks[blockType].bottomUV;

    std::array<float, 4> light;
    if(VideoConfig.smoothLight){
        light = smoothLight(chunk, face, blockPosition);
    }else{
        light = {1.0f, 1.0f, 1.0f, 1.0f};
    }

    std::vector<float> verticesData;
    switch(face){
        case Direction::South:
            // Front / South
            verticesData = {
                left, bottom, front, faceUV.U, faceUV.V, light[0],
                right, bottom, front, faceUV.U+textureStride, faceUV.V, light[1],
                right, top, front, faceUV.U+textureStride, faceUV.V+textureStride, light[2],
                left, top, front, faceUV.U, faceUV.V+textureStride, light[3]
            };
            break;

        case Direction::East:
            // Right / East
            verticesData = {
                right, bottom, front, faceUV.U, faceUV.V, light[0],
                right, bottom, back, faceUV.U+textureStride, faceUV.V, light[1],
                right, top, back, faceUV.U+textureStride, faceUV.V+textureStride, light[2],
                right, top, front, faceUV.U, faceUV.V+textureStride, light[3]
            };
            break;
        case Direction::North:
            // Back / North
            verticesData = {
                right, bottom, back, faceUV.U, faceUV.V, light[0],
                left, bottom, back, faceUV.U+textureStride, faceUV.V, light[1],
                left, top, back, faceUV.U+textureStride, faceUV.V+textureStride, light[2],
                right, top, back, faceUV.U, faceUV.V+textureStride, light[3]
            };
            break;

        case Direction::West:
            // Left / West
            verticesData = {
                left, bottom, back, faceUV.U, faceUV.V, light[0],
                left, bottom, front, faceUV.U+textureStride, faceUV.V, light[1],
                left, top, front, faceUV.U+textureStride, faceUV.V+textureStride, light[2],
                left, top, back, faceUV.U, faceUV.V+textureStride, light[3]
            };
            break;

        case Direction::Top:
            // Top
            verticesData = {
                left, top, front, topUV.U, topUV.V, light[0],
                right, top, front, topUV.U+textureStride, topUV.V, light[1],
                right, top, back, topUV.U+textureStride, topUV.V+textureStride, light[2],
                left, top, back, topUV.U, topUV.V+textureStride, light[3]
            };
            break;

        case Direction::Bottom:
            // Bottom
            verticesData = {
                left, bottom, back, bottomUV.U, bottomUV.V, light[0],
                right, bottom, back, bottomUV.U+textureStride, bottomUV.V, light[1],
                right, bottom, front, bottomUV.U+textureStride, bottomUV.V+textureStride, light[2],
                left, bottom, front, bottomUV.U, bottomUV.V+textureStride, light[3]
            };
            break;
    }

    vboBuffer.insert(vboBuffer.end(), verticesData.begin(), verticesData.end());
    std::vector<unsigned int> indicesData(6);
    if(light[0] + light[2] > light[1] + light[3]){
        indicesData[0] = 4 * numFaces + 0;
        indicesData[1] = 4 * numFaces + 1;
        indicesData[2] = 4 * numFaces + 3;

        indicesData[3] = 4 * numFaces + 1;
        indicesData[4] = 4 * numFaces + 2;
        indicesData[5] = 4 * numFaces + 3;
    }else{
        indicesData[0] = 4 * numFaces + 0;
        indicesData[1] = 4 * numFaces + 1;
        indicesData[2] = 4 * numFaces + 2;

        indicesData[3] = 4 * numFaces + 0;
        indicesData[4] = 4 * numFaces + 2;
        indicesData[5] = 4 * numFaces + 3;
    }
    eboBuffer.insert(eboBuffer.end(), indicesData.begin(), indicesData.end());
}

std::array<std::array<glm::ivec3, 8>, 6> aoOffset{{
    {{ glm::ivec3(-1,-1,1), glm::ivec3(0,-1,1), glm::ivec3(1,-1,1), glm::ivec3(1,0,1),
       glm::ivec3(1,1,1), glm::ivec3(0,1,1), glm::ivec3(-1,1,1), glm::ivec3(-1,0,1) }}, // South

    {{ glm::ivec3(1,-1,-1), glm::ivec3(0,-1,-1), glm::ivec3(-1,-1,-1), glm::ivec3(-1,0,-1),
       glm::ivec3(-1,1,-1), glm::ivec3(0,1,-1), glm::ivec3(1,1,-1), glm::ivec3(1,0,-1) }}, // North

    {{ glm::ivec3(1,-1,1), glm::ivec3(1,-1,0), glm::ivec3(1,-1,-1), glm::ivec3(1,0,-1),
       glm::ivec3(1,1,-1), glm::ivec3(1,1,0), glm::ivec3(1,1,1), glm::ivec3(1,0,1) }}, // East

    {{ glm::ivec3(-1,-1,-1), glm::ivec3(-1,-1,0), glm::ivec3(-1,-1,1), glm::ivec3(-1,0,1),
       glm::ivec3(-1,1,1), glm::ivec3(-1,1,0), glm::ivec3(-1,1,-1), glm::ivec3(-1,0,-1) }}, // West

    {{ glm::ivec3(-1,1,1), glm::ivec3(0,1,1), glm::ivec3(1,1,1), glm::ivec3(1,1,0),
       glm::ivec3(1,1,-1), glm::ivec3(0,1,-1), glm::ivec3(-1,1,-1), glm::ivec3(-1,1,0) }}, // Top

    {{ glm::ivec3(-1,-1,-1), glm::ivec3(0,-1,-1), glm::ivec3(1,-1,-1), glm::ivec3(1,-1,0),
       glm::ivec3(1,-1,1), glm::ivec3(0,-1,1), glm::ivec3(-1,-1,1), glm::ivec3(-1,-1,0) }} // Bottom
}};

std::array<float, 4> ChunkMesher::smoothLight(const Chunk &chunk, Direction surface, glm::ivec3 blockPos){
    std::array<bool, 8> nearBlocks;
    for(int i = 0; i < 8; i++){
        nearBlocks[i] = chunk.isBlock(aoOffset[static_cast<size_t>(surface)][i] + blockPos);
    }

    std::array<float, 4> light;
    light[0] = calcVertexLight(nearBlocks[7], nearBlocks[0], nearBlocks[1]);
    light[1] = calcVertexLight(nearBlocks[1], nearBlocks[2], nearBlocks[3]);
    light[2] = calcVertexLight(nearBlocks[3], nearBlocks[4], nearBlocks[5]);
    light[3] = calcVertexLight(nearBlocks[5], nearBlocks[6], nearBlocks[7]);
    return light;
}

float ChunkMesher::calcVertexLight(bool side1, bool corner, bool side2){
    float ambient = 0.58f;
    if(side1 && side2){
        return (ambient - 0.3f);
    }
    float occVal = 0.08f;
    float occlusion = ((side1) ? occVal : 0.f) + ((corner) ? occVal : 0.f) + ((side2) ? occVal : 0.f);
    return (ambient - occlusion);
}
