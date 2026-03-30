#include  "mesh_queue.h"

#include  "voxel/core/types.h"

#include <queue>
#include <mutex>
void MeshQueue::push(ChunkMesh chunkData){
	std::scoped_lock lock(mtx);
	q.push(std::move(chunkData));
}
bool MeshQueue::tryPop(ChunkMesh &buffer){
	std::scoped_lock lock(mtx);
	if(q.empty()) return false;
	buffer = std::move(q.top());
	q.pop();
	return true;
}

bool MeshQueue::empty(){
	std::scoped_lock lock(mtx);
	return q.empty();
}

