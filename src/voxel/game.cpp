#include "game.h"
#include "engine/window/window.h"
#include "engine/graphics/renderer.h"
#include "engine/graphics/text/text.h"
#include "engine/graphics/shaders/shader.h"
#include "engine/graphics/texture/texture.h"
#include "voxel/thread/mesh_queue.h"
#include "voxel/chunk/chunk.h"
#include "voxel/generation/world.h"
#include "voxel/block/block.h"
#include "voxel/player/player.h"
#include "utils/geometry.h"
#include "utils/types.h"

#include <GL/glew.h>
#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <GLFW/glfw3.h>

#include <iostream>
#include <unordered_map>
#include <mutex>
#include <thread>
#include <atomic>
#include <vector>

Game::Game() : 
    player({0, 80, 0}, this),
    gameInput(this)
{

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

    chunkThread = std::thread{&Game::chunkWorker, this};
    while(running && !glfwWindowShouldClose(window.pointer)){
        float currentFrame = glfwGetTime();
        deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;
        fps = 1 / deltaTime;

        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        glfwPollEvents();
        gameInput.process(window.pointer);

        shader.use();
        shader.setMat4("view", glm::value_ptr(player.camera.getViewMat()), false);

        int chunkGenerated = 0;
        while(chunkGenerated < 2 && !meshQueue.empty()){
         	unsigned int VAO, VBO, EBO;
        	glGenVertexArrays(1, &VAO);

            	glGenBuffers(1, &VBO);
            	glGenBuffers(1, &EBO);

            	glBindVertexArray(VAO);
            	glBindBuffer(GL_ARRAY_BUFFER, VBO);
            	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);

            	ChunkMesh chunkMesh;
            	if(!meshQueue.tryPop(chunkMesh)) break;

            	unsigned int numIndices = chunkMesh.mesh.indices.size();

            	glBufferData(GL_ARRAY_BUFFER, chunkMesh.mesh.vertices.size() * sizeof(float),
            	            chunkMesh.mesh.vertices.data(), GL_STATIC_DRAW);
            	glBufferData(GL_ELEMENT_ARRAY_BUFFER, numIndices * sizeof(unsigned int),
            	            chunkMesh.mesh.indices.data(), GL_STATIC_DRAW);

            	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
            	        glEnableVertexAttribArray(0);
            	        glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3*sizeof(float)));
            	        glEnableVertexAttribArray(1);
            	        glVertexAttribPointer(2, 1, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(5*sizeof(float)));
            	        glEnableVertexAttribArray(2);

            	        activeChunks[chunkMesh.position] = ChunkBufferID{VAO, VBO, EBO, numIndices};
            	        chunkGenerated++;
        	}
            for(auto &chunk : activeChunks){
                    renderer.render(chunk.second.VAO, chunk.second.numIndices);
            }

        if(debugMode){
            float left_padding = 20.f;
            Text fps_text = Text("fps: " + std::to_string(fps), left_padding, 20.f, 2.f, 2.f);
            fps_text.draw();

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

}

void Game::chunkWorker(){
    while(true){
        if(stopThread) return;
        while(!chunkGenerator.newChunks.empty()){
            std::vector<float> vertices;
            std::vector<unsigned int> indices;

            glm::ivec3 pos = chunkGenerator.newChunks.front();

            int numFaces = chunkGenerator.chunks.at(pos)->getVerticesData(vertices);
            chunkGenerator.chunks.at(pos)->getIndicesData(indices, numFaces);

            ChunkMesh meshData{{std::move(vertices), std::move(indices)}, pos};
            meshQueue.push(std::move(meshData));

            chunkGenerator.newChunks.pop();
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
