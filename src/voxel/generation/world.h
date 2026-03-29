#pragma once

#include "voxel/generation/noise.h"

class World {
	private:
		Noise base;
		Noise hill;
		Noise mountain;
		int seed;
	public:
		World(int seed = 42);
		int gen(double x, double z);
};
