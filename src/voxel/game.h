#pragma once

#include "engine/window/window.h"
#include "voxel/thread/mesh_queue.h"
#include "engine/graphics/renderer.h"
#include "engine/graphics/shaders/shader.h"
#include "voxel/player/player.h"
#include "voxel/chunk/chunk.h"
#include "voxel/chunk/chunk_mesher.h"
#include "voxel/IO/input.h"
#include "utils/hash_function.h"

#include <vector>
#include <ctime>
#include <unordered_map>
#include <unordered_set>
#include <queue>
#include <thread>
#include <mutex>
#include <atomic>

struct ChunkBufferID {
	unsigned int VAO, VBO, EBO;
	unsigned int numIndices;
};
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
        World world{std::time(nullptr)};
        ChunkMesher chunkMesher;

	    MeshQueue finishedQueue;
        std::unordered_map<glm::ivec3, ChunkBufferID, iVec3Hasher> activeChunks;
	    std::unordered_set<glm::ivec3, iVec3Hasher> desiredChunks;
	    std::unordered_map<glm::ivec3, float , iVec3Hasher> pendingChunks; // Key = chunk positin, val = chunk distance
	    std::mutex mtx;

	    int renderDistance = 14;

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

        void worker();
	    std::tuple<unsigned int, unsigned int, unsigned int> uploadGPU(MeshData mesh);
	    void unloadGPU(unsigned int VBO, unsigned int VAO, unsigned int EBO);
};
