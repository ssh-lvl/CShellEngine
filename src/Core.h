#ifndef CSHELL_CORE_H
#define CSHELL_CORE_H

#include <assert.h>
#include "Types.h"
#include <stdlib.h>
#include <stdio.h>

//// namespace Core

extern int*** Core___grid; // Game grid, 3D int array, kind of like a 'tilemap'. Where you put basically everything, such as: the player, enemies, UI, the world, etc. 

void Core___initCore(Vector3i* grid_size_); // Initialize the core. Defines game grid at runtime
void Core___cleanupCore(); // Cleans up allocated memory from the core.

////

#endif