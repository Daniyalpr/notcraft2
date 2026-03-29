#pragma once
#include <libnoise/noise.h>
class Noise{
	private:
		noise::module::Perlin perlin;
		float max, min;
	public:
		Noise();
		Noise(float freq, float lacunarity, int octaveCount, float persistance, int seed, float max, float min);
		double operator()(double x, double y);
};
