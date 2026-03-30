#include "chunk.h"
#include "voxel/generation/world.h"
#include "voxel/core/config.h"
#include "voxel/block/block.h"

#include <glm/glm.hpp>

#include <vector>
#include <utility>
#include <iostream>

int Chunk::getIndex(glm::ivec3 pos, bool isLocalPos) const {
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
	int h = world->gen(x, z);
	for(int i = 0; i <= h; i++){
		int idx = getIndex({x, i, z}, false);
		blocks.at(idx) = GRASS;
	}
}

Chunk::Chunk(glm::ivec3 position, World *world) : 
    position(position),
    world(world)
{
	blocks.resize(CHUNK_SIZE * CHUNK_SIZE * CHUNK_HEIGHT);
	for(int i = 0; i < CHUNK_SIZE; i++){
		for(int j = 0; j < CHUNK_SIZE; j++){
			generate(i + position.x * CHUNK_SIZE, j + position.z * CHUNK_SIZE);
		}
	}
}
bool Chunk::isBlock(glm::ivec3 position) const {
	int height = world->gen(position.x, position.z);
	return height >= position.y;
}

BlockType Chunk::getBlock(glm::ivec3 position) const {
    return blocks.at(getIndex(position));
}
