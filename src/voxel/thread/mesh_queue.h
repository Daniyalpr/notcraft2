#pragma once

#include "voxel/core/types.h"

#include <glm/glm.hpp>

#include <vector>
#include <queue>
#include <mutex>
struct ChunkCompare {
	bool operator()(const ChunkMesh &a, const ChunkMesh &b){
		return a.distance > b.distance;
	}
};
class MeshQueue {
	private:
		std::priority_queue<ChunkMesh, std::vector<ChunkMesh>, ChunkCompare> q;
		std::mutex mtx;
	public:
		MeshQueue() = default;
		bool empty();
		void push(ChunkMesh chunkData);
		bool tryPop(ChunkMesh &buffer);
};
