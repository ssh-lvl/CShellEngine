#ifndef CSHELL_TYPES_H
#define CSHELL_TYPES_H

#include <stdbool.h>

typedef struct {
    int x;
    int y;
}Vector2i;

typedef struct {
    int x;
    int y;
    int z;
}Vector3i;

void setVector2i_Vector(Vector2i* Vector_, Vector2i* Data_);
void setVector3i_Vector(Vector3i* Vector_, Vector3i* Data_);
void setVector2i_IntArray(Vector2i* Vector_, int Data_[2]);
void setVector3i_IntArray(Vector3i* Vector_, int Data_[3]);

#endif