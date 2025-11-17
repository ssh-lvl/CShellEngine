#ifndef CSHELL_RENDERING_H
#define CSHELL_RENDERING_H

#include "Core.h"

//// namespace Rendering

extern CharMap* Rendering___char_map; // Array of mappings from ids on game grid to chars on screen.
extern char* Rendering___override_buffer; // Overlayed on-top of the back_buffer before rendering. Used for forcefully rendering specific things that cannot be put on the grid map for some reason. 
extern char* Rendering___front_buffer; // Printed to the console.
extern char* Rendering___back_buffer; // Created in background while rendering.
extern char* Rendering___init_string; // Printed to the console at the start of rendering. Used for disabling the cursor, etc, when starting render engine.
extern char* Rendering___clear_string; // Printed every time the screen 'clears'. Used to clear the console for next frame.
extern char* Rendering___close_string; // Printed when closing render engine, used for say, re-enabling the cursor, saying goodbye, etc.

void Rendering___init();

////

#endif