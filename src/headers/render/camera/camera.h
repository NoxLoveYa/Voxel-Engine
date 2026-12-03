#pragma once

#include "math/vector3.h"
#include "render/ray.h"

// Convention: +X right, +Y up, +Z forward. yaw = 0, pitch = 0 looks down +Z.
// Angles are in degrees.
class Camera
{
public:
    Camera();

    void setPosition(const Vec3f &position);
    const Vec3f &getPosition() const;

    // Pitch is clamped to [-89, 89]: at +-90 the basis is undefined.
    void updateOrientation(float pitch, float yaw);

    void setFOV(float fov);
    float getFOV() const;

    // Ray through a point of the image. u, v in [0, 1], (0, 0) = top-left corner;
    // pass pixel centres: u = (px + 0.5) / width, v = (py + 0.5) / height.
    // aspect = width / height. The direction is normalized.
    Ray getRay(float u, float v, float aspect) const;

    const Vec3f &getForward() const;
    const Vec3f &getRight() const;
    const Vec3f &getUp() const;

private:
    void updateBasisVectors();

    static constexpr Vec3f worldUp{0.0f, 1.0f, 0.0f};

    Vec3f position{0.0f, 0.0f, 0.0f};

    float pitch = 0.0f;
    float yaw = 0.0f;
    float fov = 90.0f;

    // Computed by updateBasisVectors(), never set directly.
    Vec3f forward;
    Vec3f right;
    Vec3f up;
};
