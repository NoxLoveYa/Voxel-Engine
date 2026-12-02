#pragma once

#include "file.h"
#include "renderer.h"

class Voxel
{
public:
    Voxel() = default;
    ~Voxel() = default;

    void Loop();

private:
    File file;
    Renderer renderer;
};
