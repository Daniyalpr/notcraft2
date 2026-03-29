#pragma once
#include <glm/glm.hpp>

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
		static void writeFaceData(std::vector<float> &buffer, BlockFace face, int id, glm::ivec3 position);
};
