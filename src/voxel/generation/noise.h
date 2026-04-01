#pragma once

#include "voxel/generation/FastNoiseLite.h"

class Noise{
	private:
		float max, min, bias, pow;
        FastNoiseLite noise;
	public:
		Noise();
		Noise(float freq, float lacunarity, int octaveCount, float persistance, int seed, float max, float min, float bias = 0.f, float pow = 1.f);
		double operator()(double x, double y);
		double operator()(double x, double y, double z);
};
