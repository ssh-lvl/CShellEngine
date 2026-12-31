#pragma once
#ifndef CSHELL_RAND_H
#define CSHELL_RAND_H

#include "Types.h"
#include "Core.h"

//// namespace Random

extern uint64_t Random___random_state;
extern uint64_t Random___seeded_state;
extern bool Random___use_seeded;


uint64_t Random___generateSeed();
uint32_t Random___nextUint32(uint64_t *state);
uint64_t Random___nextUint64(uint64_t *state);

void Random___setSeed(uint64_t seed);

int32_t Random___randomRange_Int(int32_t min, int32_t max);
double Random___randomNumber_Double();
float Random___randomNumber_Float();


////


#endif