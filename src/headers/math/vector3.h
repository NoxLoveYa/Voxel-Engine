#pragma once

#include <cmath>
#include <concepts>
#include <type_traits>

// 3D vector. Use Vector3<float> (Vec3f) for positions and directions,
// Vector3<int> (Vec3i) for voxel coordinates and colors.
template <typename T>
struct Vector3
{
    T x{};
    T y{};
    T z{};

    constexpr Vector3() = default;
    constexpr Vector3(T x, T y, T z) : x(x), y(y), z(z) {}

    // Explicit conversion between element types: Vec3f(someVec3i)
    template <typename U>
    constexpr explicit Vector3(const Vector3<U> &v)
        : x(static_cast<T>(v.x)), y(static_cast<T>(v.y)), z(static_cast<T>(v.z)) {}

    // Axis access by index (0 = x, 1 = y, 2 = z). Handy for per-axis loops like grid DDA.
    constexpr T &operator[](int i) { return i == 0 ? x : (i == 1 ? y : z); }
    constexpr const T &operator[](int i) const { return i == 0 ? x : (i == 1 ? y : z); }

    constexpr Vector3 &operator+=(const Vector3 &v) { x += v.x; y += v.y; z += v.z; return *this; }
    constexpr Vector3 &operator-=(const Vector3 &v) { x -= v.x; y -= v.y; z -= v.z; return *this; }
    constexpr Vector3 &operator*=(T s) { x *= s; y *= s; z *= s; return *this; }
    constexpr Vector3 &operator/=(T s) { x /= s; y /= s; z /= s; return *this; }

    // Hidden friends: not templates themselves, so `v * 2` works for a Vec3f (2 converts to float).
    friend constexpr Vector3 operator+(Vector3 a, const Vector3 &b) { return a += b; }
    friend constexpr Vector3 operator-(Vector3 a, const Vector3 &b) { return a -= b; }
    friend constexpr Vector3 operator-(const Vector3 &v) { return {-v.x, -v.y, -v.z}; }
    friend constexpr Vector3 operator*(Vector3 v, T s) { return v *= s; }
    friend constexpr Vector3 operator*(T s, Vector3 v) { return v *= s; }
    friend constexpr Vector3 operator/(Vector3 v, T s) { return v /= s; }

    // Component-wise product (a.x*b.x, a.y*b.y, a.z*b.z). This is NOT the dot product.
    friend constexpr Vector3 operator*(const Vector3 &a, const Vector3 &b) { return {a.x * b.x, a.y * b.y, a.z * b.z}; }

    friend constexpr bool operator==(const Vector3 &, const Vector3 &) = default;
};

using Vec3f = Vector3<float>;
using Vec3i = Vector3<int>;

// a . b : how much a and b point the same way. 0 means perpendicular.
template <typename T>
constexpr T dot(const Vector3<T> &a, const Vector3<T> &b)
{
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

// a x b : a vector perpendicular to both a and b. Order matters: cross(b, a) == -cross(a, b).
template <typename T>
constexpr Vector3<T> cross(const Vector3<T> &a, const Vector3<T> &b)
{
    return {
        a.y * b.z - a.z * b.y,
        a.z * b.x - a.x * b.z,
        a.x * b.y - a.y * b.x,
    };
}

// Squared length. Cheaper than length(); use it when you only compare distances.
template <typename T>
constexpr T lengthSquared(const Vector3<T> &v)
{
    return dot(v, v);
}

template <std::floating_point T>
T length(const Vector3<T> &v)
{
    return std::sqrt(lengthSquared(v));
}

// Same direction, length 1. The caller must not pass a zero vector.
template <std::floating_point T>
Vector3<T> normalize(const Vector3<T> &v)
{
    return v / length(v);
}
