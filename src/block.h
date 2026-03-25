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
		int id;
		bool isVisible;
		int x; int y; int z;
                std::vector<float> color;
		std::vector<float> tUV;
		std::vector<float> bUV;
		std::vector<float> fUV;
		Block();
                Block(int id, bool isVisible, int x, int y, int z);
		void writeFaceData(std::vector<float> &buffer, BlockFace face);
};
