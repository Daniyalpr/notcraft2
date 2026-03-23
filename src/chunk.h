#pragma once
#include "block.h"
#include "colors.h"
#include "world.h"
#include "mesh.h"
#include "config.h"
#include <vector>
class Chunk {
	private:
		World *world;
		Mesh mesh{};
		unsigned int VBO, EBO, VAO;
		std::vector<Block> blocks;

		void genBlocksByHeight(int x, int z);
		void destroyBlocks();
	public:
		int getBlockIndex(int x, int y, int z);
		void updateVBO();
		float xpos, zpos;	
		Chunk(float xpos, float zpos, World *world);
		void draw();
		void destroy();
};
