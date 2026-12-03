#pragma once

#include "helpers/file.h"
#include "render/camera/camera.h"
#include "render/renderer.h"
#include "world/voxel_grid.h"

class VoxelEngine
{
public:
    VoxelEngine();
    ~VoxelEngine() = default;

    void Loop();

private:
    // Fills the world with a small test scene and points the camera at it.
    void buildTestScene();

    File file;
    Renderer renderer;
    Camera camera;
    VoxelGrid world;
};
