#include "Rendering.h"

CharMap* Rendering___char_map; // Array of mappings from ids on game grid to chars on screen.
char* Rendering___override_buffer; // Overlayed on-top of the back_buffer before rendering. Used for forcefully rendering specific things that cannot be put on the grid map for some reason. 
char* Rendering___front_buffer; // Printed to the console.
char* Rendering___back_buffer; // Created in background while rendering.
char* Rendering___init_string; // Printed to the console at the start of rendering. Used for disabling the cursor, etc, when starting render engine.
char* Rendering___clear_string; // Printed every time the screen 'clears'. Used to clear the console for next frame.
char* Rendering___close_string; // Printed when closing render engine, used for say, re-enabling the cursor, saying goodbye, etc.

