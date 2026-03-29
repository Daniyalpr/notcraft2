#pragma once
#include "voxel/block/block.h"
#include "voxel/core/config.h"
#include "voxel/generation/world.h"
#include "engine/camera.h"
#include "utils/hash_function.h"

#include <glm/glm.hpp>

#include <vector>
#include <queue>
#include <unordered_map>
#include <utility>
#include <memory>
class Chunk {
	private:
        	glm::ivec3 pos;
		std::vector<int> blocks;
		World world;
		void generate(int x, int z);
	public:
		void mesh(MeshData &buffer);
		Chunk() = default;
		Chunk(glm::ivec3 position);
		bool isBlock(glm::ivec3 position);
		int getBlockIndex(glm::ivec3 pos, bool isLocalPos = true);
};
