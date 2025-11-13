#ifndef CSHELL_CORE_H
#define CSHELL_CORE_H

#include <assert.h>
#include "Types.h"
#include <stdlib.h>
#include <stdio.h>

//// namespace Core

extern int*** Core___grid;

void Core___initCore(Vector3i* grid_size_);
void Core___cleanupCore();

////

#endif