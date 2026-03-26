#include "world.h"

#include <libnoise/noise.h>
#include <ctime>
World::World(float freq, int octaveCount, int seed){
	perlin.SetFrequency(freq);      // Feature size
    	perlin.SetLacunarity(2.0);     // Freq multiplier per octave
    	perlin.SetOctaveCount(octaveCount);      // Number of noise layers
    	perlin.SetPersistence(0.5);    // Amplitude decrease per octave
    	perlin.SetSeed(seed);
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
