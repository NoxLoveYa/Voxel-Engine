#include "voxel_engine.h"

void Voxel::Loop()
{
    renderer.render_loop();
    file.write("test_output.ppm", renderer.getRenderedData());
}
