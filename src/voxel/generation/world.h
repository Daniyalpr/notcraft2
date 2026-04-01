#pragma once

#include "voxel/generation/noise.h"

class World {
	private:
		Noise base;
		Noise temp;
		int seed;
	public:
		World(int seed = 42);
		int generateHeight(double x, double z);
		float generateTemp(double x, double z);
};
