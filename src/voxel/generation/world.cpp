#include "world.h"

#include "voxel/generation/noise.h"

#include <cmath>
#include <ctime>
#include <iostream>

World::World(int seed) :
       	seed(std::time(nullptr)),
       	base({0.006f, 2.0f, 6, 0.5, seed, 5, 2}),
       	mountain({0.01f, 1.5f, 2, 0.7f, seed, 4.5f, 0})
{
}

int World::gen(double x, double z){
	int h = std::pow(base(x, z), 3.0f);
	return std::min(255, h);
}
