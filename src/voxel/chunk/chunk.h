#pragma once
#include "voxel/block/block.h"
#include "engine/camera.h"
#include "voxel/generation/world.h"

#include <vector>
#include <queue>
#include <unordered_map>
#include <utility>
#include <memory>
class ChunkGenerator;
struct hashFunc {
	std::size_t operator()(const std::pair<int, int> &p) const{
		std::hash<int> hasher{};
		std::size_t h1 = hasher(p.first);
		std::size_t h2 = hasher(p.second);
		return h1 ^ (h2 << 1);
	}
};
class Chunk {
	private:
		World *world;
		ChunkGenerator *chunkMan;
		void genBlocksByHeight(int x, int z);
		void destroyBlocks();
	public:
		std::vector<Block> blocks;
		unsigned int getVerticesData(std::vector<float> &buffer);
		void getIndicesData(std::vector<unsigned int> &buffer, int numFaces);
		float xpos, zpos;	
		Chunk() = default;
		Chunk(int xpos, int zpos, World *world, ChunkGenerator *chunkMan);
		void destroy();
};

class ChunkGenerator {
	public:
                std::unordered_map<std::pair<int, int>, std::unique_ptr<Chunk>, hashFunc> chunks;
		std::queue<std::pair<int, int>> newChunks;
		World world{.004f, 6};
                ChunkGenerator();
		void updateChunks();
                bool blockExists(int x, int z, int y);
};
