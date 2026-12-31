#include "Rendering.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <assert.h>

//// namespace Rendering

int Rendering____char_map_capacity = 0;
int Rendering___char_map_size; // Size of char map, very important. Used to iterate over char map during rendering.
CharMap** Rendering___char_map; // Array of mappings from ids on game grid to chars on screen.
char* Rendering___override_buffer; // Overlayed on-top of the buffer before rendering. Used for forcefully rendering specific things that cannot be put on the grid map for some reason. 
char* Rendering___buffer; // Printed to the console.
char* Rendering___init_string = ""; // Printed to the console at the start of rendering. Used for disabling the cursor, etc, when starting render engine.
char* Rendering___clear_string = ""; // Printed every time the screen 'clears'. Used to clear the console for next frame.
char* Rendering___close_string = ""; // Printed when closing render engine, used for say, re-enabling the cursor, saying goodbye, etc.
char* Rendering___previous_locale = ""; // Locale to return to.
double Rendering___render_time; // Amount of time it took to render.
int Rendering___starting_y = 0; // Which y layer to start rendering from, used to have the engine ignore grid layers used for raw data.

void Rendering___ensureBufferCapacity(char** buffer, size_t needed) {
	if (!*buffer) {
		*buffer = malloc(needed > 64 ? needed : 64);
		assert(*buffer);
	} else if (strlen(*buffer) + 1 < needed) {
		size_t current = strlen(*buffer) + 1;
		size_t newcap = current;
		while (newcap < needed) newcap *= 2;
		*buffer = realloc(*buffer, newcap);
		assert(*buffer);
	}
}

void Rendering___initMappings(int initial_capacity) {
    Rendering___char_map = malloc(sizeof(CharMap*) * initial_capacity);
    Rendering____char_map_capacity = initial_capacity;
    Rendering___char_map_size = 0;
}

void Rendering___init(void (*rendering_init_finished)()) {
    assert(Core___grid != NULL);
    Rendering___previous_locale = setlocale(LC_ALL, NULL);

    setlocale(LC_ALL, "en_US.UTF-8");
    Rendering___initMappings(4);

    // Allocate buffers dynamically
    Rendering___buffer = malloc(64);
    Rendering___buffer[0] = '\0';
    Rendering___override_buffer = malloc(64);
    Rendering___override_buffer[0] = '\0';

    printf("%s", Rendering___init_string);
    if (rendering_init_finished != NULL) {
        rendering_init_finished();
    }
}

void Rendering___cleanup(void (*pre_rendering_cleanup)()) {
    if (pre_rendering_cleanup != NULL) {
        pre_rendering_cleanup();
    }

    for (int i = 0; i < Rendering___char_map_size; i++) {
        free(Rendering___char_map[i]->str);
        free(Rendering___char_map[i]);
    }
    free(Rendering___char_map);

    free(Rendering___buffer);
    free(Rendering___override_buffer);

    printf("%s", Rendering___close_string);
    setlocale(LC_ALL, Rendering___previous_locale);
}

// Attempt to render game grid
void Rendering___render(void (*pre_screen_print)()) {
    assert(Core___grid != NULL);
    clock_t start_render_time_ = clock();
    Rendering___buffer[0] = '\0';
    bool temp_contag = false;
    for (int x = 0; x < Core___grid_size.x; x++) {
        for (int z = 0; z < Core___grid_size.z; z++) {
            for (int y = Core___grid_size.y-1; y > Rendering___starting_y-1; y--) {
                int id_ = Core___grid[x][y][z];
                if (id_ != 0) {
                    for (int i = 0; i < Rendering___char_map_size; i++) { 
                        if (Rendering___char_map[i]->id == id_) {
                            size_t needed = strlen(Rendering___buffer) + strlen(Rendering___char_map[i]->str) + 1;
                            Rendering___ensureBufferCapacity(&Rendering___buffer, needed);
                            strcat(Rendering___buffer, Rendering___char_map[i]->str);
                            temp_contag = true;
                            break;
                        }
                    }
                    if (temp_contag) {
                        temp_contag = false;
                        break;
                    }
                }
            }
        }
    }

    // Probably not the best method but it should work.
    if (Rendering___override_buffer) {
        size_t len = strlen(Rendering___buffer) < strlen(Rendering___override_buffer) ? strlen(Rendering___buffer) : strlen(Rendering___override_buffer);
        for (size_t i = 0; i < len; i++) {
            Rendering___buffer[i] = Rendering___override_buffer[i];
        }
    }

    if (pre_screen_print != NULL) {
        pre_screen_print();
    }

    // Print clear string and buffer to screen. Not the best method however I cannot currently be bothered.
    printf("%s%s", Rendering___clear_string, Rendering___buffer);
    clock_t end_render_time_ = clock();
    Rendering___render_time = (double)(end_render_time_ - start_render_time_) / CLOCKS_PER_SEC;
}

void Rendering___setMapping(int id, const char* str) {
    for (int i = 0; i < Rendering___char_map_size; i++) {
        if (Rendering___char_map[i]->id == id) {
            free(Rendering___char_map[i]->str);
            Rendering___char_map[i]->str = Rendering___strdup(str);
            return;
        }
    }

    if (Rendering___char_map_size >= Rendering____char_map_capacity) {
        int new_cap_ = (Rendering____char_map_capacity == 0) ? 4 : Rendering____char_map_capacity * 2;
        Rendering___char_map = realloc(Rendering___char_map, sizeof(CharMap*) * new_cap_);
        Rendering____char_map_capacity = new_cap_;
    }

    CharMap* entry = malloc(sizeof(CharMap));
    entry->id = id;
    entry->str = Rendering___strdup(str);

    Rendering___char_map[Rendering___char_map_size] = entry;
    Rendering___char_map_size++;
}

char* Rendering___strdup(const char* src) {
    size_t len = strlen(src) + 1;
    char* out = malloc(len);
    memcpy(out, src, len);
    return out;
}

////
