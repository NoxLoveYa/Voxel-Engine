#pragma once

#include <numbers>

constexpr float degToRad(float degrees)
{
    return degrees * std::numbers::pi_v<float> / 180.0f;
}

constexpr float radToDeg(float radians)
{
    return radians * 180.0f / std::numbers::pi_v<float>;
}
