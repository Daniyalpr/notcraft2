#pragma once

#include "utils/types.h"

#include <vector>
#include <queue>
#include <mutex>

class MeshQueue {
	private:
		std::queue<MeshData> q;
		std::mutex mtx;
	public:
		MeshQueue() = default;
		bool empty();
		void push(MeshData meshData);
		bool tryPop(MeshData &buffer);
};
