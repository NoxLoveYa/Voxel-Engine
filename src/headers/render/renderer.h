#pragma once

#include <string>
#include <sstream>
#include <vector>

#include "math/vector2.h"
#include "math/vector3.h"

#include "render/camera/camera.h"
#include "render/trace.h"
#include "world/voxel_grid.h"

class Renderer
{
public:
    Renderer() = default;
    ~Renderer() = default;

    void render(const std::string &data);

    void render_loop(const Camera &camera, const VoxelGrid &world);

    const std::string& getRenderedData() const;

private:
    // Color seen by a ray that hits nothing. Blends from skyHorizonColor to skyZenithColor
    // as the ray points higher. Returns 0..1 per channel.
    Vec3f skyColor(const Vec3f &direction) const;

    // Color of a voxel face: its color darkened by which way the face points, so cubes look 3D.
    // Returns 0..1 per channel.
    Vec3f shadeHit(const RayHit &hit) const;

    std::string renderedData;

    Vector2<int> resolution = Vector2<int>(800, 600);

    Vec3f skyZenithColor{0.53f, 0.81f, 0.92f};  // sky blue (135, 206, 235), straight up
    Vec3f skyHorizonColor{1.0f, 1.0f, 1.0f};    // white, straight down
};
