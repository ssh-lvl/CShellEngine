#include "Types.h"

// Set a 2 int vector to another vector's data
void setVector2i_Vector(Vector2i* Vector_, Vector2i* Data_) {
    Vector_->x = Data_->x;
    Vector_->y = Data_->y;
}

// Set a 3 int vector to another vector's data
void setVector3i_Vector(Vector3i* Vector_, Vector3i* Data_) {
    Vector_->x = Data_->x;
    Vector_->y = Data_->y;
    Vector_->z = Data_->z;
}

// Set a 2 int vector to an int array's data
void setVector2i_IntArray(Vector2i* Vector_, int Data_[2]) {
    Vector_->x = Data_[0];
    Vector_->y = Data_[1];
}

// Set a 3 int vector to an int array's data
void setVector3i_IntArray(Vector3i* Vector_, int Data_[3]) {
    Vector_->x = Data_[0];
    Vector_->y = Data_[1];
    Vector_->z = Data_[2];
}