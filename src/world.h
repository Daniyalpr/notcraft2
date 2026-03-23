#pragma once
#include <libnoise/noise.h>
class World{
	private:
		noise::module::Perlin perlin;
	public:
		World(float freq);
		World(float freq, int seed);
		int gen(double x, double y);
};
