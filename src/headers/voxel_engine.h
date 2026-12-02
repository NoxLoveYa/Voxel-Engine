#pragma once

#include "helpers/file.h"
#include "render/renderer.h"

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
