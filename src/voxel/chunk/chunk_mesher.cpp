#include "chunk_mesher.h"

#include "utils/types.h"
#include "voxel/core/config.h"
#include "voxel/core/texture_info.h"

#include <cstdint>

void ChunkMesher::build(const Chunk &chunk, MeshData &mesh){
    int numFaces = 0;
    std::vector<float> vbo;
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
                    appendFaceData(vbo, direction, currentBlock, {x, y, z});
                }
                numFaces += face.size();
            }
        }
    }

    std::vector<unsigned int> ebo(numFaces * 6);
    for(int i = 0; i < numFaces; i++){
                ebo[6 * i + 0] = 4 * i + 0;
                ebo[6 * i + 1] = 4 * i + 1;
                ebo[6 * i + 2] = 4 * i + 2;
                ebo[6 * i + 3] = 4 * i + 0;
                ebo[6 * i + 4] = 4 * i + 2;
                ebo[6 * i + 5] = 4 * i + 3;
        }
    mesh = {std::move(vbo), std::move(ebo)};
}

float topLight = 1.0f;  
float eastLight = 0.95f;
float southLight = 0.8f;
float westLight = 0.75f;
float northLight = 0.6f;
float bottomLight = 0.2f;

void ChunkMesher::appendFaceData(std::vector<float> &buffer, Direction face, BlockType blockType, glm::ivec3 blockPosition){
    float left = blockPosition.x - BLOCK_SIZE/2;
    float right = blockPosition.x + BLOCK_SIZE/2;
    float top = blockPosition.y + BLOCK_SIZE/2;
    float bottom = blockPosition.y - BLOCK_SIZE/2;
    float front = blockPosition.z + BLOCK_SIZE/2;
    float back = blockPosition.z - BLOCK_SIZE/2;

    UV faceUV = Blocks[blockType].faceUV;
    UV topUV = Blocks[blockType].topUV;
    UV bottomUV = Blocks[blockType].bottomUV;

    std::vector<float> faceData;
    switch(face){
        case Direction::South:
            // Front / South
            faceData = {
                left, bottom, front, faceUV.U, faceUV.V, southLight,
                right, bottom, front, faceUV.U+textureStride, faceUV.V, southLight,
                right, top, front, faceUV.U+textureStride, faceUV.V+textureStride, southLight,
                left, top, front, faceUV.U, faceUV.V+textureStride, southLight
            };
            break;

        case Direction::East:

            // Right / East
            faceData = {
                right, bottom, front, faceUV.U, faceUV.V, eastLight,
                right, bottom, back, faceUV.U+textureStride, faceUV.V, eastLight,
                right, top, back, faceUV.U+textureStride, faceUV.V+textureStride, eastLight,
                right, top, front, faceUV.U, faceUV.V+textureStride, eastLight
            };
            break;
        case Direction::North:
            // Back / North
            faceData = {
                left, bottom, back, faceUV.U, faceUV.V, northLight,
                right, bottom, back, faceUV.U+textureStride, faceUV.V, northLight,
                right, top, back, faceUV.U+textureStride, faceUV.V+textureStride, northLight,
                left, top, back, faceUV.U, faceUV.V+textureStride, northLight
            };
            break;

        case Direction::West:
            // Left / West
            faceData = {
                left, bottom, front, faceUV.U, faceUV.V, westLight,
                left, bottom, back, faceUV.U+textureStride, faceUV.V, westLight,
                left, top, back, faceUV.U+textureStride, faceUV.V+textureStride, westLight,
                left, top, front, faceUV.U, faceUV.V+textureStride, westLight
            };
            break;

        case Direction::Top:
            // Top
            faceData = {
                left, top, front, topUV.U, topUV.V, topLight,
                left, top, back, topUV.U+textureStride, topUV.V, topLight,
                right, top, back, topUV.U+textureStride, topUV.V+textureStride, topLight,
                right, top, front, topUV.U, topUV.V+textureStride, topLight
            };
            break;

        case Direction::Bottom:
            // Bottom
            faceData = {
                left, bottom, front, bottomUV.U, bottomUV.V, bottomLight,
                left, bottom, back, bottomUV.U+textureStride, bottomUV.V, bottomLight,
                right, bottom, back, bottomUV.U+textureStride, bottomUV.V+textureStride, bottomLight,
                right, bottom, front, bottomUV.U, bottomUV.V+textureStride, bottomLight
            };
            break;
    }

    buffer.insert(buffer.end(), faceData.begin(), faceData.end());
}

