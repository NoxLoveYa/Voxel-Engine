#include "render/camera/camera.h"

#include <algorithm>
#include <cmath>

#include "math/angles.h"

void Camera::updateOrientation(float pitch, float yaw)
{
    this->pitch = std::clamp(pitch, -89.0f, 89.0f);
    this->yaw = yaw;
    updateBasisVectors();
}

void Camera::updateBasisVectors()
{
    const float p = degToRad(pitch);
    const float y = degToRad(yaw);

    // Already unit length: cos^2 + sin^2 = 1 for each angle.
    forward = {std::cos(p) * std::sin(y), std::sin(p), std::cos(p) * std::cos(y)};

    // Perpendicular to worldUp, so always level. Its length is cos(pitch), hence the normalize.
    right = normalize(cross(worldUp, forward));

    // forward and right are perpendicular unit vectors, so up is unit length too.
    up = cross(forward, right);
}

const Vec3f &Camera::getForward() const
{
    return forward;
}

const Vec3f &Camera::getRight() const
{
    return right;
}

const Vec3f &Camera::getUp() const
{
    return up;
}
