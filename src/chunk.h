#pragma once
#include "block.h"
#include "colors.h"
#include "world.h"
#include "mesh.h"
#include "config.h"
#include <vector>
#include <map>
#include <utility>
class ChunkManager;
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
                std::map<std::pair<int, int>, Chunk> chunks;
        public:
                World world{.004f, 6};
                ChunkManager();
                void draw();
                bool blockExists(int x, int z, int y);
};
