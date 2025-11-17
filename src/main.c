#include "Core.h"
#include "Rendering.h" 

int main() {
    Vector3i grid_size_ = {3,1,2};
    Core___initCore(&grid_size_);
    Rendering___init();
    Rendering___setMapping(1,"Hello World!\n");
    Core___grid[0][0][0] = 1;
    Rendering___render();
    Rendering___cleanup();
    Core___cleanupCore();
    return 0;
}