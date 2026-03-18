#pragma once
#include <vector>
std::vector<float> FlattenColors(const std::vector<std::vector<float>> &colors){
	std::vector<float> out;
	out.reserve(3 * colors.size());
	for(auto &c : colors){
		out.insert(out.begin(), c.begin(), c.end());
	}
	return out;
}
