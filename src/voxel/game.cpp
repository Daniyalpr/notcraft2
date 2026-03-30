#include "game.h"
#include "engine/window/window.h"
#include "engine/graphics/renderer.h"
#include "engine/graphics/text/text.h"
#include "engine/graphics/shaders/shader.h"
#include "engine/graphics/texture/texture.h"
#include "voxel/thread/mesh_queue.h"
#include "voxel/chunk/chunk.h"
#include "voxel/chunk/chunk_mesher.h"
#include "voxel/generation/world.h"
#include "voxel/block/block.h"
#include "voxel/player/player.h"
#include "voxel/core/config.h"
#include "voxel/core/types.h"
#include "utils/geometry.h"
#include "utils/types.h"

#include <GL/glew.h>
#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <GLFW/glfw3.h>

#include <iostream>
#include <unordered_map>
#include <unordered_set>
#include <mutex>
#include <thread>
#include <chrono>
#include <csignal>
#include <queue>
#include <atomic>
#include <vector>

std::atomic<bool> killProgram = false;

void signalHandler(int signum){
    killProgram = true;
}

Game::Game() : 
    player({0, 80, 0}, this),
    gameInput(this)
{
    std::signal(SIGINT, signalHandler);
    std::signal(SIGTERM, signalHandler);

    glfwSetWindowUserPointer(window.pointer, this);

    glfwSetKeyCallback(window.pointer, GameInput::keyCallback);
    glfwSetCursorPosCallback(window.pointer, GameInput::mouseCallback);
    glfwSetInputMode(window.pointer, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

    glEnable(GL_DEPTH_TEST);

    glm::mat4 projectionMat = glm::mat4(1.0f);
    projectionMat = glm::perspective(glm::radians(45.0f),(float)window.config.width/(float)window.config.height, 0.1f, 700.f);

    shader.use();
    shader.setMat4("projection", glm::value_ptr(projectionMat), false);


}

void Game::run(){
    running = true;

    float lastFrame = 0.f;

    chunkThread = std::thread{&Game::worker, this};
    while(!killProgram && running && !glfwWindowShouldClose(window.pointer)){
        float currentFrame = glfwGetTime();
        deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;
        fps = 1 / deltaTime;


        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        glfwPollEvents();
        gameInput.process(window.pointer);

        shader.use();
        shader.setMat4("view", glm::value_ptr(player.camera.getViewMat()), false);

    	// Chunk Generation
    	glm::ivec3 playerChunk = {floor(player.position.x/CHUNK_SIZE), 0, floor(player.position.z/CHUNK_SIZE)};
    	desiredChunks.clear();
    	for(int x = playerChunk.x - renderDistance; x <= playerChunk.x + renderDistance; x++){
    		for(int z = playerChunk.z - renderDistance; z <= playerChunk.z + renderDistance; z++){
    			desiredChunks.insert({x, 0, z});
    		}
    	}
    	for(auto it = activeChunks.begin(); it != activeChunks.end(); ){
    		if(desiredChunks.count(it->first) == 0){
    			ChunkBufferID &ch = it->second;
    			unloadGPU(ch.VBO, ch.VAO, ch.EBO);
    			it = activeChunks.erase(it);
    		}else{
    			++it;
    		}
    	}

    	{
    		std::scoped_lock lock(mtx);
    		for(auto pos : desiredChunks){
    			if(activeChunks.count(pos) == 0 && pendingChunks.count(pos) == 0){
    				glm::vec3 d = player.position - (float)CHUNK_SIZE * glm::vec3(pos);
    				float dist = glm::dot(d, d);
    				pendingChunks.emplace(pos, dist);
    			}
    		}
    	}


        int chunkGenerated = 0;
        while(chunkGenerated < 3){
            ChunkMesh chunkMesh;
		    if(!finishedQueue.tryPop(chunkMesh)) break;
		    glm::ivec3 position = chunkMesh.position;
		    unsigned int numIndices = chunkMesh.mesh.ebo.size();
		    const auto [vbo, vao, ebo] = uploadGPU(std::move(chunkMesh.mesh));
		    activeChunks[position] = ChunkBufferID{vao, vbo, ebo, numIndices};
		    chunkGenerated++;
        }
        for(auto &[pos, chunk] : activeChunks){
                 renderer.render(chunk.VAO, chunk.numIndices);
        }

        if(debugMode){
            float left_padding = 20.f;
            Text fpsText = Text("fps: " + std::to_string(fps), left_padding, 20.f, 2.f, 2.f);
            fpsText.draw();

            std::string txt1 = "position x: " + std::to_string(player.position.x) +
                " y: " + std::to_string(player.position.y) +
                " z: " + std::to_string(player.position.z);
            Text text1_obj = Text(txt1 , left_padding, 40.f, 2.f, 2.f);
            text1_obj.draw();

            std::string txt2 = "front x: " + std::to_string(player.camera.front.x) +
                " y: " + std::to_string(player.camera.front.y) +
                " z: " + std::to_string(player.camera.front.z);
            Text text2_obj = Text(txt2 , left_padding, 60.f, 2.f, 2.f);
            text2_obj.draw();

        }

        glfwSwapBuffers(window.pointer);
    }

    stop();
}

glm::ivec3 lastChunk;
void Game::worker(){
	while(true){
		if(stopThread) break;
		glm::ivec3 chunkPosition;
		float chunkDist;
		{
			std::scoped_lock<std::mutex> lock(mtx);
			if(pendingChunks.empty()){
				continue;
			}
			chunkPosition = pendingChunks.begin()->first;
			chunkDist = pendingChunks.begin()->second;
		}
		Chunk currentChunk{chunkPosition, &world};

		ChunkMesh chunkData;
        ChunkMesher::build(currentChunk, chunkData.mesh);
		//currentChunk.mesh(chunkData.mesh);
		chunkData.position = chunkPosition;
		chunkData.distance = chunkDist;

		{
			std::scoped_lock<std::mutex> lock(mtx);
			finishedQueue.push(std::move(chunkData));
			pendingChunks.erase(chunkPosition);
		}
	}
}

void Game::stop(){
    running = false;
    stopThread = true;
    chunkThread.join();

    for(auto &chunk : activeChunks){
        glDeleteVertexArrays(1, &chunk.second.VAO);
        glDeleteBuffers(1, &chunk.second.VBO);
        glDeleteBuffers(1, &chunk.second.EBO);
    }

    glfwTerminate();
    std::cout << "Game Stopped!" << std::endl;
}

std::tuple<unsigned int, unsigned int, unsigned int> Game::uploadGPU(MeshData mesh){
	unsigned int VBO, VAO, EBO;
	glGenVertexArrays(1, &VAO);
	
	glGenBuffers(1, &VBO);
	glGenBuffers(1, &EBO);
	
	glBindVertexArray(VAO);
	glBindBuffer(GL_ARRAY_BUFFER, VBO);
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
	
	unsigned int numIndices = mesh.ebo.size();
	
	glBufferData(GL_ARRAY_BUFFER, mesh.vbo.size() * sizeof(float),
	            mesh.vbo.data(), GL_STATIC_DRAW);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, numIndices * sizeof(unsigned int),
	            mesh.ebo.data(), GL_STATIC_DRAW);
	
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
	glEnableVertexAttribArray(0);
	glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3*sizeof(float)));
	glEnableVertexAttribArray(1);
	glVertexAttribPointer(2, 1, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(5*sizeof(float)));
	glEnableVertexAttribArray(2);
	return {VBO, VAO, EBO};
}

void Game::unloadGPU(unsigned int VBO, unsigned int VAO, unsigned int EBO){
        glDeleteVertexArrays(1, &VAO);
        glDeleteBuffers(1, &VBO);
        glDeleteBuffers(1, &EBO);
}
