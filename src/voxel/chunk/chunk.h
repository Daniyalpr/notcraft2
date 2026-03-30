#pragma once
#include "voxel/block/block.h"
#include "voxel/core/config.h"
#include "voxel/generation/world.h"
#include <glm/glm.hpp>

#include <vector>
class Chunk {
	private:
		std::vector<BlockType> blocks;
		World *world;
		void generate(int x, int z);
	public:
		Chunk() = default;
		Chunk(glm::ivec3 position, World *world);
        glm::ivec3 position;
		bool isBlock(glm::ivec3 position) const;
		int getIndex(glm::ivec3 pos, bool isLocalPos = true) const;
        BlockType getBlock(glm::ivec3 position) const;
};
