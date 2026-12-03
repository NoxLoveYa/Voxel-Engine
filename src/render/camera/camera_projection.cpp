#include "render/camera/camera.h"

#include <cmath>

#include "math/angles.h"

void Camera::setFOV(float fov)
{
    this->fov = fov;
}

float Camera::getFOV() const
{
    return fov;
}

Ray Camera::getRay(float u, float v, float aspect) const
{
    // 0..1 -> -1..1, centred on the image. y is flipped: image rows go down, +Y goes up.
    const float x = 2.0f * u - 1.0f;
    const float y = 1.0f - 2.0f * v;

    // Half the height of the image plane at distance 1 in front of the camera.
    const float halfHeight = std::tan(degToRad(fov) * 0.5f);

    // Walk 1 along forward, then sideways along right and up to reach the point on the plane.
    const Vec3f direction = forward + (x * aspect * halfHeight) * right + (y * halfHeight) * up;

    return {position, normalize(direction)};
}
