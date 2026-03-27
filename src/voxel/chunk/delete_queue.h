#pragma once 

#include "utils/types.h"

#include <queue>
#include <mutex>

class ChunkDeleteQueue {
    private:
        std::queue<Position> q;
        std::mutex mtx;
    public:
        ChunkDeleteQueue() = default;
        void push(Position pos);
        bool tryPop(Position &buffer);
        bool empty();
};
