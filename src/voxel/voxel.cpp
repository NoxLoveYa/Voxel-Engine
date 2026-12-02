#include "voxel_engine.h"

void Voxel::Loop()
{
    renderer.render("P3\n3 1\n255\n255 0 0 0 255 0 0 0 255");
    file.write("test_output.ppm", renderer.getRenderedData());
}
