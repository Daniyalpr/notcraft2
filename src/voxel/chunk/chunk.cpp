#include "chunk.h"
#include "voxel/generation/world.h"
#include "voxel/block/block.h"

#include <glm/glm.hpp>

#include <vector>
#include <map>
#include <utility>
#include <iostream>

int getBlockIndex(glm::ivec3 pos, bool localPos=false){
	if(!localPos){
		pos.x = (pos.x % 16 + 16) % 16;
		pos.z = (pos.z % 16 + 16) % 16;
	}
	if(pos.y<0 || pos.y>256) std::cerr << "Error y is not in range 0-255. y: " << pos.y << "\n";
	return pos.x * 16 * 256 + pos.z * 256 + pos.y;
}

void Chunk::genBlocksByHeight(int x, int z){
	/**
	 * x and z are exact location, They are not relative location
	 */
	int h = this->world->gen(x, z);
	for(int i = 0; i < h; i++){
		int idx = getBlockIndex({x, i, z});
		blocks.at(idx) = Block(1, true, {x, i, z});
	}
}

Chunk::Chunk(glm::ivec3 position, World *world, ChunkGenerator *chunkGenerator) : 
    pos(position), world(world), chunkGenerator(chunkGenerator)
{
	blocks.resize(16 * 16 * 256);
	for(int i = 0; i < 16; i++){
		for(int j = 0; j < 16; j++){
			genBlocksByHeight(i + pos.x, j + pos.z);
		}
	}
}
unsigned int Chunk::getVerticesData(std::vector<float> &buffer){
	int numFaces = 0;
	for(int i = pos.x; i < 16 + pos.x; i++){
		for(int j = pos.z; j < 16+pos.z; j++){
			for(int k = 0; k < 256; k++){
				Block &curBlock = blocks.at(getBlockIndex({i, k, j}));
				if(!curBlock.isVisible) continue;
				std::vector<BlockFace> face; 
				if(!chunkGenerator->blockExists({i+1, k, j})){
					face.push_back(BlockFace::East);
				}
				if(!chunkGenerator->blockExists({i-1, k, j})){
					face.push_back(BlockFace::West);
				}
				if(!chunkGenerator->blockExists({i, k+1, j})){
					face.push_back(BlockFace::Top);
				}
				if(!chunkGenerator->blockExists({i, k-1, j})){
					face.push_back(BlockFace::Bottom);
				}
				if(!chunkGenerator->blockExists({i, k, j+1})){
					face.push_back(BlockFace::South);
				}
				if(!chunkGenerator->blockExists({i, k, j-1})){
					face.push_back(BlockFace::North);
				}

				for(auto f : face){
				       	curBlock.writeFaceData(buffer, f);
				}
				numFaces += face.size();
			}
		}
	}
	return numFaces;
}
void Chunk::getIndicesData(std::vector<unsigned int> &buffer, int numFaces){
	buffer.resize(numFaces * 6);
	for(int i = 0; i < numFaces; i++){
                buffer[6 * i + 0] = 4 * i + 0;
                buffer[6 * i + 1] = 4 * i + 1;
                buffer[6 * i + 2] = 4 * i + 2;
                buffer[6 * i + 3] = 4 * i + 0;
                buffer[6 * i + 4] = 4 * i + 2;
                buffer[6 * i + 5] = 4 * i + 3;
        }
}
void Chunk::destroyBlocks(){
	blocks.clear();
}

ChunkGenerator::ChunkGenerator(){
        for(int i = 0; i < 12; i++){
                for(int j = 0; j < 12; j++){
                    glm::ivec3 chunkPos{i*16, 0, j*16};
                    chunks.emplace(chunkPos, std::make_unique<Chunk>(chunkPos, &world, this));
			        newChunks.push(chunkPos);
                }
        }
}

bool ChunkGenerator::blockExists(glm::ivec3 blockPosition){
	if(blockPosition.y<0 || blockPosition.y>=256) return false;
	int chunkX = std::floor(blockPosition.x/16.0f) * 16;
	int chunkZ = std::floor(blockPosition.z/16.0f) * 16;

	if(chunks.find({chunkX, 0, chunkZ}) != this->chunks.end()){
		int blockIdx = getBlockIndex({blockPosition.x, blockPosition.y, blockPosition.z});
		return chunks.at({chunkX, 0, chunkZ})->blocks.at(blockIdx).isVisible;
	}else {
        return false;
	}
}
