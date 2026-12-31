#pragma once
#ifndef CSHELL_RENDERING_H
#define CSHELL_RENDERING_H

#include "Core.h"
#include <locale.h>

//// namespace Rendering

extern int Rendering____char_map_capacity;
extern int Rendering___char_map_size; // Size of char map, very important. Used to iterate over char map during rendering.
extern CharMap** Rendering___char_map; // Array of mappings from ids on game grid to chars on screen.
extern char* Rendering___override_buffer; // Overlayed on-top of the buffer before rendering. Used for forcefully rendering specific things that cannot be put on the grid map for some reason. 
extern char* Rendering___buffer; // Printed to the console.
extern char* Rendering___init_string; // Printed to the console at the start of rendering. Used for disabling the cursor, etc, when starting render engine.
extern char* Rendering___clear_string; // Printed every time the screen 'clears'. Used to clear the console for next frame.
extern char* Rendering___close_string; // Printed when closing render engine, used for say, re-enabling the cursor, saying goodbye, etc.
extern char* Rendering___previous_locale; // Locale to return to.
extern double Rendering___render_time; // Amount of time it took to render.
extern int Rendering___starting_y; // Which y layer to start rendering from, used to have the engine ignore grid layers used for raw data.

void Rendering___init(void (*rendering_init_finished)()); // Initialize rendering engine.
void Rendering___cleanup(void (*pre_rendering_cleanup)());
void Rendering___render(void (*pre_screen_print)()); // Attempt to render game grid
void Rendering___setMapping(int id, const char* str);
char* Rendering___strdup(const char* src);
void Rendering___initMappings(int initial_capacity);

////

#endif