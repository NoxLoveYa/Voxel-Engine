#include "render/trace.h"

#include <algorithm>
#include <cmath>
#include <limits>

namespace
{
constexpr float infinity = std::numeric_limits<float>::infinity();

struct GridEntry
{
    float t;   // where the ray enters the grid box (0 if it starts inside)
    int axis;  // which face of the box it enters through, -1 if it starts inside
};

// Slab test: intersect the ray with the box [0, size] on every axis.
std::optional<GridEntry> enterGrid(const Ray &ray, const Vec3i &size)
{
    float tEnter = 0.0f;
    float tExit = infinity;
    int enterAxis = -1;

    for (int i = 0; i < 3; ++i)
    {
        const float o = ray.origin[i];
        const float d = ray.direction[i];
        const float hi = static_cast<float>(size[i]);

        if (d == 0.0f)
        {
            // Parallel to this slab: either always inside it or never.
            if (o < 0.0f || o > hi)
                return std::nullopt;
            continue;
        }

        float t0 = (0.0f - o) / d;
        float t1 = (hi - o) / d;
        if (t0 > t1)
            std::swap(t0, t1);

        if (t0 > tEnter)
        {
            tEnter = t0;
            enterAxis = i;
        }
        tExit = std::min(tExit, t1);

        if (tEnter > tExit)
            return std::nullopt;
    }
    return GridEntry{tEnter, enterAxis};
}
}

std::optional<RayHit> traceRay(const Ray &ray, const VoxelGrid &grid)
{
    const Vec3i &size = grid.getSize();
    const auto entry = enterGrid(ray, size);
    if (!entry)
        return std::nullopt;

    const Vec3f &origin = ray.origin;
    const Vec3f &dir = ray.direction;

    // First cell: where the ray enters the grid. Clamp because a point exactly on the far
    // face (x == size.x) floors to an index one past the end.
    const Vec3f start = origin + dir * entry->t;
    Vec3i cell;
    for (int i = 0; i < 3; ++i)
        cell[i] = std::clamp(static_cast<int>(std::floor(start[i])), 0, size[i] - 1);

    Vec3i step;     // +1 or -1: which way to move on each axis
    Vec3f tDelta;   // t needed to cross one whole cell on each axis
    Vec3f tMax;     // t at which the ray crosses the next cell border on each axis
    for (int i = 0; i < 3; ++i)
    {
        if (dir[i] > 0.0f)
        {
            step[i] = 1;
            tDelta[i] = 1.0f / dir[i];
            tMax[i] = (static_cast<float>(cell[i] + 1) - origin[i]) / dir[i];
        }
        else if (dir[i] < 0.0f)
        {
            step[i] = -1;
            tDelta[i] = -1.0f / dir[i];
            tMax[i] = (static_cast<float>(cell[i]) - origin[i]) / dir[i];
        }
        else
        {
            // Never crosses a border on this axis.
            step[i] = 0;
            tDelta[i] = infinity;
            tMax[i] = infinity;
        }
    }

    float t = entry->t;
    Vec3i normal{};
    if (entry->axis >= 0)
        normal[entry->axis] = -step[entry->axis];

    while (grid.inBounds(cell))
    {
        if (const auto color = grid.get(cell))
            return RayHit{cell, *color, t, normal};

        // Move into the neighbour whose border comes first along the ray.
        int axis = 0;
        if (tMax[1] < tMax[axis]) axis = 1;
        if (tMax[2] < tMax[axis]) axis = 2;

        cell[axis] += step[axis];
        t = tMax[axis];
        tMax[axis] += tDelta[axis];

        normal = {};
        normal[axis] = -step[axis];
    }
    return std::nullopt;
}
