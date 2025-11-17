#include "Core.h"

//// namespace Core

Vector3i Core___grid_size; // Game grid size.
int*** Core___grid = NULL;  // Game grid, 3D int array (IMPORTANT NOTE: id=0 is reserved by the engine! please do not use unless you wish to specifically render that space empty), kind of like a 'tilemap'. Where you put basically everything, such as: the player, enemies, UI, the world, etc. 

// Initialize the core. Defines game grid at runtime
void Core___initCore(Vector3i* grid_size_) {
    setVector3i_Vector(&Core___grid_size,grid_size_);
    // Very much not going to lie, pretty much stole this straight from stack overflow, dyanmically allocating 3d arrays hurts my head.
    Core___grid = malloc(grid_size_->x * (grid_size_->y + 1) * sizeof(int **));
    int** p = (int**) &Core___grid[grid_size_->x];
    int* d = malloc(grid_size_->x * grid_size_->y * grid_size_->z * sizeof(int));
    for (size_t i = 0, j; i < grid_size_->x; ++i, p += grid_size_->y)
        for (j = 0, Core___grid[i] = p; j < grid_size_->y; ++j, d += grid_size_->z)
            p[j] = d;
}

// Cleans up allocated memory from the core.
void Core___cleanupCore() {
    free(Core___grid[0][0]);
    free(Core___grid);
    Core___grid = NULL; // I'm actually not entirely sure this makes sure the grid is freed...
    assert(Core___grid == NULL); // I don't even think this could ever be hit but it probably can't hurt to have.
}

////
