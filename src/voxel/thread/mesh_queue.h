#pragma once

#include "utils/types.h"

#include <glm/glm.hpp>

#include <vector>
#include <queue>
#include <mutex>

class MeshQueue {
	private:
		std::queue<ChunkMesh> q;
		std::mutex mtx;
	public:
		MeshQueue() = default;
		bool empty();
		void push(ChunkMesh chunkData);
		bool tryPop(ChunkMesh &buffer);
};
