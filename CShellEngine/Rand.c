#include "Rand.h"

//// namespace Random

uint64_t Random___random_state = 0;
uint64_t Random___seeded_state = 0;
bool Random___use_seeded = false;

uint64_t Random___generateSeed() {
    uint64_t seed = (uint64_t)time(NULL);
	seed ^= (clock() << 32);
	uint64_t stack_entropy = (uintptr_t)&seed;
	seed ^= (stack_entropy << 16);
	seed ^= seed >> 33;
	seed *= 0x649e0bfd4eaa7aa9ULL;
	seed ^= seed >> 33;
	seed *= 0xb2341edc50c6b6a2ULL;
	seed ^= seed >> 33;
	return seed;
}

uint64_t Random___nextUint64(uint64_t* state) {
	uint64_t new_state = (*state += 0x9e3779b97f4a7c15ULL);
	new_state = (new_state ^ (new_state >> 30)) * 0xbf58476d1ce4e5b9ULL;
	new_state = (new_state ^ (new_state >> 27)) * 0x94d049bb133111ebULL;
	return new_state ^ (new_state >> 31);
}

uint32_t Random___nextUint32(uint64_t* state) {
	return (uint32_t)(Random___nextUint64(state) >> 32);
}

void Random___setSeed(uint64_t seed) {
    if (Random___use_seeded) Random___seeded_state = seed;
    else Random___random_state = seed;
}

int32_t Random___randomRange_Int(int32_t min, int32_t max) {
	if (min > max) { int32_t tmp = min; min = max; max = tmp; }
	int64_t span = (int64_t)max - (int64_t)min + 1;
	uint64_t *state = (Random___use_seeded) ? &Random___seeded_state : &Random___random_state;

	for (;;) {
		uint32_t rand = Random___nextUint32(state);
		uint32_t threshold = -span % span;
		if (rand >= threshold)
			return min + (int32_t)(rand % span);
	}
}

double Random___randomNumber_Double() {
    uint64_t *state = (Random___use_seeded) ? &Random___seeded_state : &Random___random_state;
    return (Random___nextUint64(state) >> 11) * (1.0 / (1ULL << 53));
}

float Random___randomNumber_Float() {
    uint64_t *state = (Random___use_seeded) ? &Random___seeded_state : &Random___random_state;
    return (Random___nextUint64(state) >> 40) * (1.0 / (1ULL << 24));
}

////