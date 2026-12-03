#pragma once

#include <optional>

#include "math/vector3.h"
#include "render/ray.h"
#include "world/voxel_grid.h"

struct RayHit
{
    Vec3i cell;     // the voxel that was hit
    Vec3i color;    // its color, 0..255
    float distance; // t along the ray (world units, since the direction is normalized)
    Vec3i normal;   // outward normal of the face that was hit, e.g. (0, 1, 0) = top face.
                    // (0, 0, 0) when the ray starts inside a solid voxel.
};

// Walks the ray through the grid cell by cell (Amanatides & Woo grid DDA) and returns the
// first solid voxel, or std::nullopt if the ray leaves the grid without hitting anything.
// The ray may start outside the grid. The direction must be normalized.
std::optional<RayHit> traceRay(const Ray &ray, const VoxelGrid &grid);
