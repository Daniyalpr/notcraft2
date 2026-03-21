#pragma once
#include <vector>
std::vector<float> FlattenColors(const std::vector<std::vector<float>> colors){
	std::vector<float> out;
	for(auto &c : colors){
		out.insert(out.end(), c.begin(), c.end());
	}
	return out;
}
