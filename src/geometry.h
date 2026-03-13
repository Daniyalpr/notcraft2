#pragma once
#include <vector>
/**
 * size: size of width/height of square (normalized)
 * center: position of the center of the shape (normalized)
 * colors: 6 color in RGB, flatten (if NULL it just returns the vertices without color)
 */
std::vector<float> square(float size, const std::vector<float> &center, const std::vector<float> &colors={});

