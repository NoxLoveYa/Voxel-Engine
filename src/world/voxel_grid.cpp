#include "world/voxel_grid.h"

#include <algorithm>

VoxelGrid::VoxelGrid(const Vec3i &size)
    : size(size), cells(static_cast<std::size_t>(size.x) * size.y * size.z)
{
}

const Vec3i &VoxelGrid::getSize() const
{
    return size;
}

bool VoxelGrid::inBounds(const Vec3i &cell) const
{
    return cell.x >= 0 && cell.x < size.x
        && cell.y >= 0 && cell.y < size.y
        && cell.z >= 0 && cell.z < size.z;
}

std::optional<Vec3i> VoxelGrid::get(const Vec3i &cell) const
{
    if (!inBounds(cell))
        return std::nullopt;
    return cells[index(cell)];
}

bool VoxelGrid::isSolid(const Vec3i &cell) const
{
    return get(cell).has_value();
}

void VoxelGrid::set(const Vec3i &cell, const Vec3i &color)
{
    if (inBounds(cell))
        cells[index(cell)] = color;
}

void VoxelGrid::clear(const Vec3i &cell)
{
    if (inBounds(cell))
        cells[index(cell)].reset();
}

void VoxelGrid::fill(const Vec3i &min, const Vec3i &max, const Vec3i &color)
{
    const Vec3i lo(std::max(min.x, 0), std::max(min.y, 0), std::max(min.z, 0));
    const Vec3i hi(std::min(max.x, size.x), std::min(max.y, size.y), std::min(max.z, size.z));

    for (int z = lo.z; z < hi.z; ++z)
        for (int y = lo.y; y < hi.y; ++y)
            for (int x = lo.x; x < hi.x; ++x)
                cells[index({x, y, z})] = color;
}

int VoxelGrid::index(const Vec3i &cell) const
{
    return cell.x + size.x * (cell.y + size.y * cell.z);
}
