#pragma once
#include "config.h"
#include "colors.h"
#include "mesh.h"
#include <unordered_map>
#include <vector>
#include <cstdint>
enum class BlockFace:uint8_t {
	/**
	 * If x, y, z are OpenGL axis:
	 * Positive z points toward South
	 * Positive y points toward Top 
	 * Positive x points toward East
	 */
	South,
	North,
	East,
	West,
	Top,
	Bottom
};
class Block {
        public:
		const static int dataSize =  6 * 4 * 6 * sizeof(float); // Num of surfaces * num vertices * num of floats in each vertices * sizeof(float)
                Mesh mesh;
                std::vector<float> data;
		int id;
		bool isVisible;
		int x; int y; int z;
                std::vector<float> color;
		Block();
                Block(int id, bool isVisible, int x, int y, int z);
                void draw();
		void writeFaceData(std::vector<float> &buffer, BlockFace face);
};
