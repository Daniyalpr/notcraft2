#pragma once
#include <vector>
/**
 * size: size of width/height of square (normalized)
 * center: position of the center of the shape (normalized)
 * colors: 4 color in RGB, flatten (bottom left verices gets first color, bottom right vertex gets second, top right vertex gets third and top left gets fourth color)
 */
void square(
		std::vector<float> &data,
		float size,
	       	const std::vector<float> &center, 
		const std::vector<float> &colors, 
		);

