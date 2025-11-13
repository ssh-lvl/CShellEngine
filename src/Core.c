#include "Core.h"

//// namespace Core

int*** Core___grid;

void Core___initCore(Vector3i* grid_size_) {
    Core___grid = malloc(grid_size_->x * (grid_size_->y + 1) * sizeof(int **));
    int** p = (int**) &Core___grid[grid_size_->x];
    int* d = malloc(grid_size_->x * grid_size_->y * grid_size_->z * sizeof(int));
    for (size_t i = 0, j; i < grid_size_->x; ++i, p += grid_size_->y)
        for (j = 0, Core___grid[i] = p; j < grid_size_->y; ++j, d += grid_size_->z)
            p[j] = d;
}

void Core___cleanupCore() {
    free(Core___grid[0][0]);
    free(Core___grid);
    Core___grid = NULL;
    assert(Core___grid == NULL); // I don't even think this could ever be hit but it probably can't hurt to have.
}

////
