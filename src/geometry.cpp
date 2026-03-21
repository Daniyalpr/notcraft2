#include "geometry.h"
#include <vector>
void square(
		std::vector<float> &data,
		float size, 
		const std::vector<float> &center, 
		const std::vector<float> &colors
	   ){

	float left = center[0] - size/2;
	float right = center[0] + size/2;
	float up = center[1] + size/2;
	float bottom = center[1] - size/2;

	float depth = center[2];  
	data.insert(data.end(),{
		left, bottom, depth, colors[0], colors[1], colors[2],
		right, bottom, depth, colors[3], colors[4], colors[5],
		right, up, depth, colors[6], colors[7], colors[8],
		left, up, depth, colors[9], colors[10], colors[11]
	});
}
