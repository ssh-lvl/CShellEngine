#pragma once
#ifndef CSHELL_CORE_H
#define CSHELL_CORE_H

#include <assert.h>
#include "Types.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <time.h>

//// namespace Core

extern void (*_game_loop_method)();
extern Vector3i Core___grid_size; // Game grid size.
extern int*** Core___grid; // Game grid, 3D int array (IMPORTANT NOTE: id=0 is reserved by the engine! please do not use unless you wish to specifically render that space empty), kind of like a 'tilemap'. Where you put basically everything, such as: the player, enemies, UI, the world, etc. 
extern double Core___delta_time; // How much time last frame took.

void Core___initCore(Vector3i* grid_size_, void (*game_loop_method)(), void (*on_core_init_finished)()); // Initialize the core. Defines game grid at runtime
void Core___cleanupCore(void (*pre_core_cleanup)()); // Cleans up allocated memory from the core.

extern bool Core___game_loop_quit_flag; // True is escape 
void Core___startGameLoop(void (*game_loop_quit)());

////

#endif