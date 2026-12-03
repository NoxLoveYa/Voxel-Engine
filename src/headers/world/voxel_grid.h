#pragma once

#include <optional>
#include <vector>

#include "math/vector3.h"

// A fixed-size 3D grid of voxels. Cell (x, y, z) fills the cube from (x, y, z) to (x+1, y+1, z+1).
// Each cell is either empty or holds an RGB color (0..255 per channel).
class VoxelGrid
{
public:
    explicit VoxelGrid(const Vec3i &size = {32, 32, 32});

    const Vec3i &getSize() const;

    bool inBounds(const Vec3i &cell) const;

    // Empty cells and cells outside the grid both return std::nullopt.
    std::optional<Vec3i> get(const Vec3i &cell) const;
    bool isSolid(const Vec3i &cell) const;

    // Writes outside the grid are ignored.
    void set(const Vec3i &cell, const Vec3i &color);
    void clear(const Vec3i &cell);

    // Fills every cell with min <= cell < max (max excluded), clipped to the grid.
    void fill(const Vec3i &min, const Vec3i &max, const Vec3i &color);

private:
    // Position of a cell in the flat vector: x first, then y, then z. Only valid in bounds.
    int index(const Vec3i &cell) const;

    Vec3i size;
    std::vector<std::optional<Vec3i>> cells;
};
