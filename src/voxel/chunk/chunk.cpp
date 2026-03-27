#include "chunk.h"
#include "voxel/generation/world.h"
#include "voxel/block/block.h"

#include <vector>
#include <map>
#include <utility>
#include <iostream>

int getBlockIndex(int x, int z, int y, bool localPos=false){
	if(!localPos){
		x = (x % 16 + 16) % 16;
		z = (z % 16 + 16) % 16;
	}
	if(y<0 || y>256) std::cerr << "Error y is not in range 0-255. y: " << y << "\n";
	return x * 16 * 256 + z * 256 + y;
}

void Chunk::genBlocksByHeight(int x, int z){
	/**
	 * x and z are exact location, They are not relative location
	 */
	int h = this->world->gen(x, z);
	for(int i = 0; i < h; i++){
		int idx = getBlockIndex(x, z, i);
		blocks.at(idx) = Block(4, true, x, i, z);
	}
}

Chunk::Chunk(int xpos, int zpos, World *world, ChunkGenerator *chunkMan){
	blocks.resize(16 * 16 * 256);
	this->xpos = xpos;
	this->zpos = zpos;
	this->world = world;
	this->chunkMan = chunkMan;

	for(int i = 0; i < 16; i++){
		for(int j = 0; j < 16; j++){
			genBlocksByHeight(i + this->xpos, j + this->zpos);
		}
	}
}
unsigned int Chunk::getVerticesData(std::vector<float> &buffer){
	int numFaces = 0;
	for(int i = this->xpos; i < 16 + this->xpos; i++){
		for(int j = this->zpos; j < 16+this->zpos; j++){
			for(int k = 0; k < 256; k++){
				Block curBlock = blocks.at(getBlockIndex(i, j, k));
				if(!curBlock.isVisible) continue;
				std::vector<BlockFace> face; 
				if(!chunkMan->blockExists(i+1, j, k)){
					face.push_back(BlockFace::East);
				}
				if(!chunkMan->blockExists(i-1, j, k)){
					face.push_back(BlockFace::West);
				}
				if(!chunkMan->blockExists(i, j+1, k)){
					face.push_back(BlockFace::South);
				}
				if(!chunkMan->blockExists(i, j-1, k)){
					face.push_back(BlockFace::North);
				}
				if(!chunkMan->blockExists(i, j, k+1)){
					face.push_back(BlockFace::Top);
				}
				if(!chunkMan->blockExists(i, j, k-1)){
					face.push_back(BlockFace::Bottom);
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
	this->blocks.clear();
}

ChunkGenerator::ChunkGenerator(){
        for(int i = 0; i < 3; i++){
                for(int j = 0; j < 3; j++){
                        chunks.emplace(std::make_pair(i*16, j*16), std::make_unique<Chunk>(i*16, j*16, &world, this));
			newChunks.push(std::make_pair(i*16, j*16));
                }
        }
}

bool ChunkGenerator::blockExists(int x, int z, int y){
	if(y<0 || y>=256) return false;
	int chunkX = std::floor(x/16.f) * 16;
	int chunkZ = std::floor(z/16.f) * 16;

	if(chunks.find({chunkX, chunkZ}) != this->chunks.end()){
		int blockIdx = getBlockIndex(x, z, y);
		return chunks.at({chunkX, chunkZ})->blocks.at(blockIdx).isVisible;
	}else {
		return false;
	}
}
