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

void Chunk::generate(){
	for(int i = 0; i < CHUNK_SIZE; i++){
		for(int j = 0; j < CHUNK_SIZE; j++){
            int x = position.x * CHUNK_SIZE + i;
            int z = position.z * CHUNK_SIZE + j;

	        int h = world->generateHeight(x, z);
            for(int k = 0; k < CHUNK_HEIGHT; k++){
                int y = k;
		        int idx = getIndex({i, k, j}, true);
                if(y > h){
		            blocks.at(idx) = AIR;
                }else{
	                int temp = world->generateTemp(x, z);
                    if(temp > 50){
		                blocks.at(idx) = DESERT_GRASS;
                    }else if(-10 < temp){
		                blocks.at(idx) = GRASS;
                    }else{
		                blocks.at(idx) = SNOW;
                    }
                }
            }
		}
	}
}

Chunk::Chunk(glm::ivec3 position, World *world) : 
    position(position),
    world(world)
{
	blocks.resize(CHUNK_SIZE * CHUNK_SIZE * CHUNK_HEIGHT);
    generate();
}
bool Chunk::isBlock(glm::ivec3 position) const {
	int height = world->generateHeight(position.x, position.z);
	return height >= position.y;
}

BlockType Chunk::getBlock(glm::ivec3 position) const {
    return blocks.at(getIndex(position));
}
