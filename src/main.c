#include "Core.h"

int main() {
    Vector3i grid_size_ = {3,1,2};
    Core___initCore(&grid_size_);
    Core___grid[0][0][0] = 4;
    printf("%d\n",Core___grid[0][0][0]);
    printf("%d\n",Core___grid[1][0][0]);
    Core___grid[0][0][0] = 1;
    printf("%d\n",Core___grid[0][0][0]);
    Core___cleanupCore();
    return 0;
}