#define FNL_IMPL
#include "voxel/generation/FastNoiseLite.h"

#include "world.h"

#include <ctime>
#include <iostream>


Noise::Noise(){};
Noise::Noise(float freq, float lacunarity, int octaveCount, float persistance, int seed, float max, float min, float bias, float pow):
	max(max), min(min), bias(bias), pow(pow)
{
    noise.SetSeed(seed);
    noise.SetNoiseType(FastNoiseLite::NoiseType_OpenSimplex2);
    noise.SetFrequency(freq);
    noise.SetFractalType(FastNoiseLite::FractalType_FBm);
    noise.SetFractalOctaves(octaveCount);
    noise.SetFractalLacunarity(lacunarity);
    noise.SetFractalGain(persistance);
}

double Noise::operator()(double x, double y){
	float out = noise.GetNoise(x, y);
	out = (out+1)/2 * (max-min) + min;
    out = std::pow(out, pow);
	return out + bias;
}

double Noise::operator()(double x, double y, double z){
	float out = noise.GetNoise(x, y, z);
	out = (out+1)/2 * (max-min) + min;
    out = std::pow(out, pow);
	return out + bias;
}
