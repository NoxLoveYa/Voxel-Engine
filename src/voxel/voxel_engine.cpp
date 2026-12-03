#include "voxel_engine.h"

VoxelEngine::VoxelEngine()
{
    buildTestScene();
}

void VoxelEngine::Loop()
{
    renderer.render_loop(camera, world);
    file.write("test_output.ppm", renderer.getRenderedData());
}

void VoxelEngine::buildTestScene()
{
    // 32 x 32 x 32 world. Floor on y = 0, a few objects standing on it.
    world.fill({0, 0, 0}, {32, 1, 32}, {96, 168, 72});     // grass floor
    world.fill({6, 1, 10}, {10, 5, 14}, {200, 60, 50});    // red cube 4 x 4 x 4
    world.fill({19, 1, 14}, {22, 10, 17}, {60, 110, 200}); // blue pillar 3 x 9 x 3
    world.fill({12, 1, 22}, {17, 3, 27}, {230, 190, 60});  // yellow slab 5 x 2 x 5
    world.fill({24, 1, 6}, {26, 3, 8}, {150, 80, 200});    // small purple cube 2 x 2 x 2

    // Outside the grid, in front of it, looking slightly down at the scene.
    camera.setPosition({16.0f, 10.0f, -8.0f});
    camera.updateOrientation(-20.0f, 0.0f);
}
