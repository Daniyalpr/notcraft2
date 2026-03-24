#pragma once
#include <libnoise/noise.h>
#include <ctime>
class World{
	private:
		noise::module::Perlin perlin;
	public:
		World();
		World(float freq, int octaveCount, int seed);
		World(float freq, int octaveCount);
		int gen(double x, double y);
};
