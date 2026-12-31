#include "Core.h"

//// namespace Core

void (*_game_loop_method)() = NULL;
Vector3i Core___grid_size; // Game grid size.
int*** Core___grid = NULL;  // Game grid, 3D int array (IMPORTANT NOTE: id=0 is reserved by the engine! please do not use unless you wish to specifically render that space empty), kind of like a 'tilemap'. Where you put basically everything, such as: the player, enemies, UI, the world, etc. 
double Core___delta_time; // How much time last frame took.

// Initialize the core. Defines game grid at runtime
void Core___initCore(Vector3i* grid_size_, void (*game_loop_method)(), void (*on_core_init_finished)()) {
    setVector3i_Vector(&Core___grid_size,grid_size_);
    assert(game_loop_method != NULL);
    _game_loop_method = game_loop_method;
    grid_size_->x+=1;
    grid_size_->y+=1;
    grid_size_->z+=1;

    // Very much not going to lie, pretty much stole this straight from stack overflow, dyanmically allocating 3d arrays hurts my head.
    Core___grid = malloc(grid_size_->x * (grid_size_->y + 1) * sizeof(int **));
    int** p = (int**) &Core___grid[grid_size_->x];
    int* d = malloc(grid_size_->x * grid_size_->y * grid_size_->z * sizeof(int));
    for (size_t i = 0, j; i < grid_size_->x; ++i, p += grid_size_->y)
        for (j = 0, Core___grid[i] = p; j < grid_size_->y; ++j, d += grid_size_->z)
            p[j] = d;
    
    if (on_core_init_finished != NULL) {
        on_core_init_finished();
    }
}

// Cleans up allocated memory from the core.
void Core___cleanupCore(void (*pre_core_cleanup)()) {
    if (pre_core_cleanup != NULL) {
        pre_core_cleanup();
    }
    free(Core___grid[0][0]);
    free(Core___grid);
    Core___grid = NULL; // I'm actually not entirely sure this makes sure the grid is freed...
    assert(Core___grid == NULL); // I don't even think this could ever be hit but it probably can't hurt to have.
}

bool Core___game_loop_quit_flag = false; // True is escape 
void Core___startGameLoop(void (*game_loop_quit)()) {
    assert(_game_loop_method != NULL);
    while (!Core___game_loop_quit_flag) {
        clock_t start_frame_time_ = clock();
        _game_loop_method();
        clock_t end_frame_time_ = clock();
        Core___delta_time = (double)(end_frame_time_ - start_frame_time_) / CLOCKS_PER_SEC;
    }
    if (game_loop_quit != NULL) {
        game_loop_quit();
    }
}

////
