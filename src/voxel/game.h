#pragma once

#include "engine/window/window.h"
#include "engine/thread/mesh_queue.h"
#include "engine/graphics/renderer.h"
#include "engine/graphics/shaders/shader.h"
#include "voxel/player/player.h"
#include "voxel/chunk/chunk.h"
#include "voxel/IO/input.h"
#include "voxel/types/chunk_buffer_id.h"

#include <vector>
#include <thread>
#include <atomic>

class Game {
    public:
        Window window{windowConf};
        GameInput gameInput;
        Player player;
        float deltaTime;
        bool debugMode = true;

        Game();
        void run();
        void stop();

    private:
        ChunkGenerator chunkGenerator;
        MeshQueue meshQueue;
        Shader shader{
                "../src/engine/graphics/shaders/vertex.glsl",
                "../src/engine/graphics/shaders/fragment.glsl"
        };
        Texture tex1{"../src/voxel/assets/textures/texture_atlas_256.png"};
        Renderer renderer{&shader, &tex1, "ourTexture"};
        bool running = true;
        int fps;

        std::atomic<bool> stopThread = false;
        std::thread chunkThread;

        std::vector<ChunkBufferID> activeChunks;
        void chunkWorker();
};
