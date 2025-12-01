#pragma once
#ifndef CSHELL_TYPES_H
#define CSHELL_TYPES_H

#include <stdbool.h>
#include <stdint.h>

typedef struct {
    int x;
    int y;
}Vector2i; // Simple data type, stores 2 ints in one object

typedef struct {
    int x;
    int y;
    int z;
}Vector3i; // Simple data type, stores 3 ints in one object

typedef struct {
    int id; // Id of string
    char* str; // String to print
}CharMap; // Used to define what ids print as. String is used instead of char specifically to allow color, etc. (It is not recommended to set this to more than one character, as it will mess with rendering, Visual only.).

void setVector2i_Vector(Vector2i* Vector_, Vector2i* Data_); // Set a 2 int vector to another vector's data
void setVector3i_Vector(Vector3i* Vector_, Vector3i* Data_); // Set a 3 int vector to another vector's data
void setVector2i_IntArray(Vector2i* Vector_, int Data_[2]); // Set a 2 int vector to an int array's data
void setVector3i_IntArray(Vector3i* Vector_, int Data_[3]); // Set a 3 int vector to an int array's data

#endif