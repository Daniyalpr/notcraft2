#include "world.h"

#include <libnoise/noise.h>
#include <ctime>
#include <iostream>

Noise::Noise(){};
Noise::Noise(float freq, float lacunarity, int octaveCount, float persistance, int seed, float max, float min):
	max(max), min(min)
{
	perlin.SetFrequency(freq);      // Feature size
    	perlin.SetLacunarity(lacunarity);     // Freq multiplier per octave
    	perlin.SetOctaveCount(octaveCount);      // Number of noise layers
    	perlin.SetPersistence(persistance);    // Amplitude decrease per octave
    	perlin.SetSeed(seed);
}

double Noise::operator()(double x, double y){
	double out = perlin.GetValue(x, y, 0.0f);
	out = (out+1)/2 * (max-min) + min;
	return out;
}
