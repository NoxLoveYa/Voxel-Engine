#include "render/camera/camera.h"

Camera::Camera()
{
    updateBasisVectors();
}

void Camera::setPosition(const Vec3f &position)
{
    this->position = position;
}

const Vec3f &Camera::getPosition() const
{
    return position;
}
