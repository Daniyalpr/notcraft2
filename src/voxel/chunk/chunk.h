#pragma once
#include "voxel/block/block.h"
#include "engine/camera.h"
#include "voxel/generation/world.h"
#include "engine/graphics/mesh.h"

#include <vector>
#include <unordered_map>
#include <utility>
#include <memory>
class ChunkManager;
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
		ChunkManager *chunkMan;
		Mesh mesh{};
		unsigned int VBO, EBO, VAO;
		void genBlocksByHeight(int x, int z);
		void destroyBlocks();
	public:
		std::vector<Block> blocks;
		void updateVBO();
		float xpos, zpos;	
		Chunk();
		Chunk(float xpos, float zpos, World *world, ChunkManager *chunkMan);
		void draw();
		void destroy();
};

class ChunkManager {
        private:
                std::unordered_map<std::pair<int, int>, std::unique_ptr<Chunk>, hashFunc> chunks;
		Camera *camera;
	public:
		World world{.004f, 6};
                ChunkManager(Camera *camera);
		void updateChunks();
                void draw();
                bool blockExists(int x, int z, int y);
};
