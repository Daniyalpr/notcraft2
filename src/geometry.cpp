#include "geometry.h"
#include <vector>
std::vector<float> square(
		float size, 
		const std::vector<float> &center, 
		const std::vector<float> &colors){
	float left = center[0] - size/2;
	float right = center[0] + size/2;
	float up = center[1] + size/2;
	float down = center[1] - size/2;

	float depth = center[2];  
	std::vector<float> out = {
		left, down, depth, colors[0], colors[1], colors[2],
		right, down, depth, colors[3], colors[4], colors[5],
		right, up, depth, colors[6], colors[7], colors[8],
		left, up, depth, colors[9], colors[10], colors[11],
	};
	return out;
}

