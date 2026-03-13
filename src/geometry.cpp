#include "geometry.h"
#include <vector>
std::vector<float> square(
		float size, 
		const std::vector<float> &center, 
		const std::vector<float> &colors){
	float left_ver = center[0] - size/2;
	float right_ver = center[0] + size/2;
	float up_hor = center[1] + size/2;
	float down_hor = center[1] - size/2;

	float depth = center[2];  

	if(colors.empty()){
		std::vector<float> out = {
			left_ver, down_hor, depth,
			left_ver, up_hor, depth,
			right_ver, up_hor, depth,
			left_ver, down_hor, depth,
			right_ver, down_hor, depth,
			right_ver, up_hor, depth,
		};
		return out;
	}

	std::vector<float> out = {
		left_ver, down_hor, depth, colors[0], colors[1], colors[2],
		left_ver, up_hor, depth, colors[3], colors[4], colors[5],
		right_ver, up_hor, depth, colors[6], colors[7], colors[8],
		left_ver, down_hor, depth, colors[9], colors[10], colors[11],
		right_ver, down_hor, depth, colors[12], colors[13], colors[14],
		right_ver, up_hor, depth, colors[15], colors[16], colors[17],

	};
	return out;
}

