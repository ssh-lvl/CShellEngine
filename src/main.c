//// This file is an example.

#include "Core.h"
#include "Rendering.h" 
#include "Input.h"

void game_loop() {
    printf("main method.\n");
    Core___game_loop_quit_flag = true;
}

void render() {
    Rendering___render(NULL);
}

int main() {
    Vector3i grid_size_ = {3,1,2};
    Core___initCore(&grid_size_,&game_loop,NULL);
    Rendering___init(NULL);
    Input___setInputMode(false,false);
    Rendering___setMapping(1,"Hello World!\n");
    Core___grid[0][0][0] = 1;
    while(!Input___isKeyPressed('a'));
    printf("\na pressed\n");
    printf("%c pressed\n",Input___getKey());
    Core___startGameLoop(&render);
    printf("\ndelta time: %f\nrender time: %f\n",Core___delta_time,Rendering___render_time);
    Rendering___cleanup(NULL);
    Core___cleanupCore(NULL);
    Input___setInputMode(true,true);
    return 0;
}

////