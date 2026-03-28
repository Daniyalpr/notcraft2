#include "delete_queue.h"

#include "utils/types.h"

#include <queue>
#include <mutex>

void ChunkDeleteQueue::push(Position pos) {
    std::scoped_lock lock(mtx);
    q.push(pos);
}

bool ChunkDeleteQueue::tryPop(Position &buffer){
    std::scoped_lock lock(mtx);
    if(q.empty()) return false;
    buffer = q.front();
    q.pop();
    return true;
}

bool ChunkDeleteQueue::empty(){
    std::scoped_lock lock(mtx);
    return q.empty();
}

