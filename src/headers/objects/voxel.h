#pragma once

#include "math/vector3.h"

struct Voxel
{
    Vector3<int> position;
    Vector3<int> size;
    Vector3<int> color;

    Voxel() : position(Vector3<int>()), size(Vector3<int>()), color(Vector3<int>()) {}
    Voxel(Vector3<int> position, Vector3<int> size, Vector3<int> color) : position(position), size(size), color(color) {}
};
