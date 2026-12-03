#pragma once

#include <cmath>
#include <concepts>

// 2D vector. Use Vector2<int> (Vec2i) for sizes and pixel coordinates,
// Vector2<float> (Vec2f) for normalized screen coordinates.
template <typename T>
struct Vector2
{
    T x{};
    T y{};

    constexpr Vector2() = default;
    constexpr Vector2(T x, T y) : x(x), y(y) {}

    // Explicit conversion between element types: Vec2f(someVec2i)
    template <typename U>
    constexpr explicit Vector2(const Vector2<U> &v)
        : x(static_cast<T>(v.x)), y(static_cast<T>(v.y)) {}

    constexpr T &operator[](int i) { return i == 0 ? x : y; }
    constexpr const T &operator[](int i) const { return i == 0 ? x : y; }

    constexpr Vector2 &operator+=(const Vector2 &v) { x += v.x; y += v.y; return *this; }
    constexpr Vector2 &operator-=(const Vector2 &v) { x -= v.x; y -= v.y; return *this; }
    constexpr Vector2 &operator*=(T s) { x *= s; y *= s; return *this; }
    constexpr Vector2 &operator/=(T s) { x /= s; y /= s; return *this; }

    friend constexpr Vector2 operator+(Vector2 a, const Vector2 &b) { return a += b; }
    friend constexpr Vector2 operator-(Vector2 a, const Vector2 &b) { return a -= b; }
    friend constexpr Vector2 operator-(const Vector2 &v) { return {-v.x, -v.y}; }
    friend constexpr Vector2 operator*(Vector2 v, T s) { return v *= s; }
    friend constexpr Vector2 operator*(T s, Vector2 v) { return v *= s; }
    friend constexpr Vector2 operator/(Vector2 v, T s) { return v /= s; }

    // Component-wise product (a.x*b.x, a.y*b.y). This is NOT the dot product.
    friend constexpr Vector2 operator*(const Vector2 &a, const Vector2 &b) { return {a.x * b.x, a.y * b.y}; }

    friend constexpr bool operator==(const Vector2 &, const Vector2 &) = default;
};

using Vec2f = Vector2<float>;
using Vec2i = Vector2<int>;

template <typename T>
constexpr T dot(const Vector2<T> &a, const Vector2<T> &b)
{
    return a.x * b.x + a.y * b.y;
}

template <typename T>
constexpr T lengthSquared(const Vector2<T> &v)
{
    return dot(v, v);
}

template <std::floating_point T>
T length(const Vector2<T> &v)
{
    return std::sqrt(lengthSquared(v));
}

// Same direction, length 1. The caller must not pass a zero vector.
template <std::floating_point T>
Vector2<T> normalize(const Vector2<T> &v)
{
    return v / length(v);
}
