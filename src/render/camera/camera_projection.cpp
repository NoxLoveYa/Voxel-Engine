#include "render/camera/camera.h"

// Field of view and, later, pixel -> ray (getRay).

void Camera::setFOV(float fov)
{
    this->fov = fov;
}

float Camera::getFOV() const
{
    return fov;
}
