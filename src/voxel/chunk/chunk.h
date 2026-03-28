#pragma once
#include "voxel/block/block.h"
#include "engine/camera.h"
#include "voxel/generation/world.h"

#include <glm/glm.hpp>

#include <vector>
#include <queue>
#include <unordered_map>
#include <utility>
#include <memory>
class ChunkGenerator;
struct hashFunc {
	std::size_t operator()(const glm::ivec3 &p) const{
		std::hash<int> hasher{};
		std::size_t h1 = hasher(p.x);
		std::size_t h2 = hasher(p.z);
		return h1 ^ (h2 << 1);
	}
};
class Chunk {
	private:
		World *world;
		ChunkGenerator *chunkGenerator;
		void genBlocksByHeight(int x, int z);
		void destroyBlocks();
	public:
		std::vector<Block> blocks;
		unsigned int getVerticesData(std::vector<float> &buffer);
		void getIndicesData(std::vector<unsigned int> &buffer, int numFaces);
        glm::ivec3 pos;
		Chunk() = default;
		Chunk(glm::ivec3 position, World *world, ChunkGenerator *chunkMan);
		void destroy();
};

class ChunkGenerator {
	public:
        std::unordered_map<glm::ivec3, std::unique_ptr<Chunk>, hashFunc> chunks;
		std::queue<glm::ivec3> newChunks;
		World world{.007f, 6};
        ChunkGenerator();
		void updateChunks();
        bool blockExists(glm::ivec3 blockPosition);
};
