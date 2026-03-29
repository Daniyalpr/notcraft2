#include "chunk.h"
#include "voxel/generation/world.h"
#include "voxel/core/config.h"
#include "voxel/block/block.h"

#include <glm/glm.hpp>

#include <vector>
#include <unordered_set>
#include <map>
#include <utility>
#include <iostream>
int Chunk::getBlockIndex(glm::ivec3 pos, bool isLocalPos){
	if(!isLocalPos){
		pos.x = (pos.x % CHUNK_SIZE + CHUNK_SIZE) % CHUNK_SIZE;
		pos.z = (pos.z % CHUNK_SIZE + CHUNK_SIZE) % CHUNK_SIZE;
	}
	if(pos.x<0 || pos.x>=CHUNK_SIZE) std::cerr << "Error x is not in range 0-15. x: " << pos.x << "\n";
	if(pos.y<0 || pos.y>=CHUNK_HEIGHT) std::cerr << "Error y is not in range 0-255. y: " << pos.y << "\n";
	if(pos.z<0 || pos.z>=CHUNK_SIZE) std::cerr << "Error z is not in range 0-15. z: " << pos.z << "\n";
	return pos.x * 4096 + pos.z * 256 + pos.y;
}

void Chunk::generate(int x, int z){
	blocks.resize(CHUNK_SIZE * CHUNK_SIZE * CHUNK_HEIGHT);
	int h = world.gen(x, z);
	for(int i = 0; i <= h; i++){
		int idx = getBlockIndex({x, i, z}, false);
		blocks.at(idx) = 1;
	}
}

Chunk::Chunk(glm::ivec3 position) : 
    pos(position)
{
	blocks.resize(CHUNK_SIZE * CHUNK_SIZE * CHUNK_HEIGHT);
	for(int i = 0; i < CHUNK_SIZE; i++){
		for(int j = 0; j < CHUNK_SIZE; j++){
			generate(i + pos.x * CHUNK_SIZE, j + pos.z * CHUNK_SIZE);
		}
	}
}
bool Chunk::isBlock(glm::ivec3 position){
	int height = world.gen(position.x, position.z);
	return height >= position.y;
}
void Chunk::mesh(MeshData &buffer){
	int numFaces = 0;
	std::vector<float> vbo;
	for(int i = 0; i < CHUNK_SIZE; i++){
		for(int j = 0; j < CHUNK_SIZE; j++){
			for(int k = 0; k < CHUNK_HEIGHT; k++){
				int currentBlock = blocks.at(getBlockIndex({i, k, j}));
				if(currentBlock == 0) continue;
				std::vector<BlockFace> face; 

				int x = pos.x * CHUNK_SIZE + i;
				int y = k;
				int z = pos.z * CHUNK_SIZE + j;
				if(!isBlock({x+1, y, z})){
					face.push_back(BlockFace::East);
				}
				if(!isBlock({x-1, y, z})){
					face.push_back(BlockFace::West);
				}
				if(!isBlock({x, y+1, z})){
					face.push_back(BlockFace::Top);
				}
				if(!isBlock({x, y-1, z})){
					face.push_back(BlockFace::Bottom);
				}
				if(!isBlock({x, y, z+1})){
					face.push_back(BlockFace::South);
				}
				if(!isBlock({x, y, z-1})){
					face.push_back(BlockFace::North);
				}
				for(auto f : face){
					Block::writeFaceData(vbo, f, currentBlock, {x, y, z});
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
	buffer = {std::move(vbo), std::move(ebo)};
}
