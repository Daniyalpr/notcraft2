#include "chunk.h"
#include "colors.h"
#include "world.h"
#include "block.h"
#include "mesh.h"
#include "config.h"
#include <vector>

void Chunk::genBlocksByHeight(int x, int z){
	/**
	 * x and z are exact location, They are not relative location
	 */
        std::vector<float> col = FlattenColors({BROWN, BROWN, GREEN, GREEN});
	int h = (*this->world).gen(x, z);
	for(int i = 0; i < h; i++){
		blocks[this->getBlockIndex(x-this->xpos, z-this->zpos, i)] = Block(1, true, x, i, z);
	}
}

Chunk::Chunk(float xpos, float zpos, World *world){
	blocks.resize(16 * 16 * 256);
	this->xpos = xpos;
	this->zpos = zpos;
	this->world = world;

	for(int i = 0; i < 16; i++){
		for(int j = 0; j < 16; j++){
			genBlocksByHeight(i + this->xpos, j + this->zpos);
		}
	}
	this->updateVBO();
}
int Chunk::getBlockIndex(int x, int z, int y){
	return x * 16 * 256 + z * 256 + y;
}
void Chunk::updateVBO(){
	std::vector<float> data;
	int numVisibleFaces = 0;
	auto blockExists = [](int x, int z, int y) {
   		 return
   		     x >= 0 && x < 16 &&
   		     z >= 0 && z < 16 &&
   		     y >= 0 && y < 256;
	};
	for(int i = 0; i < 16; i++){
		for(int j = 0; j < 16; j++){
			for(int k = 0; k < 256; k++){
				Block curBlock = blocks[getBlockIndex(i, j, k)];
				if(!curBlock.isVisible) continue;
				std::vector<BlockFace> face; 
				if(!blockExists(i+1, j, k)){
					face.push_back(BlockFace::East);
				}else if(!blocks[getBlockIndex(i+1, j, k)].isVisible){
					face.push_back(BlockFace::East);
				}
				if(!blockExists(i-1, j, k)){
					face.push_back(BlockFace::West);
				}else if(!blocks[getBlockIndex(i-1, j, k)].isVisible){
					face.push_back(BlockFace::West);
				}
				if(!blockExists(i, j+1, k)){
					face.push_back(BlockFace::South);
				}else if(!blocks[getBlockIndex(i, j+1, k)].isVisible){
					face.push_back(BlockFace::South);
				}
				if(!blockExists(i, j-1, k)){
					face.push_back(BlockFace::North);
				}else if(!blocks[getBlockIndex(i, j-1, k)].isVisible){
					face.push_back(BlockFace::North);
				}
				if(!blockExists(i, j, k+1)){
					face.push_back(BlockFace::Top);
				}else if(!blocks[getBlockIndex(i, j, k+1)].isVisible){
					face.push_back(BlockFace::Top);
				}
				if(!blockExists(i, j, k-1)){
					face.push_back(BlockFace::Bottom);
				}else if(!blocks[getBlockIndex(i, j, k-1)].isVisible){
					face.push_back(BlockFace::Bottom);
				}

				for(auto f : face){
				       	curBlock.writeFaceData(data, f);
				}
				numVisibleFaces += face.size();
			}
		}
	}
	mesh.write(data.size() * sizeof(float), data.data(), numVisibleFaces );

}
void Chunk::destroyBlocks(){
	this->blocks.clear();
}
void Chunk::draw(){
	mesh.draw();
}
