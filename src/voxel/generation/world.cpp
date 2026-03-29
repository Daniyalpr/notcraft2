#include "world.h"

#include <libnoise/noise.h>
#include <ctime>
#include <iostream>
World::World(float freq, int octaveCount, int seed){
	perlin.SetFrequency(2);      // Feature size
    	perlin.SetLacunarity(1.3);     // Freq multiplier per octave
    	perlin.SetOctaveCount(octaveCount);      // Number of noise layers
    	perlin.SetPersistence(0.7);    // Amplitude decrease per octave
    	perlin.SetSeed(seed);
}

World::World(){
	perlin.SetFrequency(0.005f);      // Feature size
    	perlin.SetLacunarity(2.0f);     // Freq multiplier per octave
    	perlin.SetOctaveCount(6);      // Number of noise layers
    	perlin.SetPersistence(0.65f);    // Amplitude decrease per octave
    	perlin.SetSeed(0);
}
World::World(float freq, int octaveCount){
	perlin.SetFrequency(freq);      // Feature size
    perlin.SetLacunarity(2.0);     // Freq multiplier per octave
    perlin.SetOctaveCount(octaveCount);      // Number of noise layers
    perlin.SetPersistence(0.5);    // Amplitude decrease per octave
    perlin.SetSeed(std::time(nullptr));
}

int World::gen(double x, double y){
	float out = perlin.GetValue(x, y, 0.f);
	out = (out + 1)/2 * 80;
	return (int)out;
}
