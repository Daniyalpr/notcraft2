#include "world.h"

#include "voxel/generation/noise.h"

#include <cmath>
#include <ctime>
#include <iostream>

World::World(int seed) :
       	seed(seed),
       	base({0.006f, 2.0f, 6, 0.5, seed, 4, 1}),
       	temp({0.001f, 3.f, 2, 0.7f, seed, 100, -50})
{
}

int World::generateHeight(double x, double z){
	int h = std::pow(base(x, z), 3.0f);
	return std::min(255, h);
}

float World::generateTemp(double x, double z){
    return temp(x, z);
}
