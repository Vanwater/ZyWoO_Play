#pragma once
#include <Windows.h>
#include <directxmath.h> // For DirectXMath::XMScalarSinCos
#include <cmath>         // For std::sqrt, std::fabs, std::sin, std::cos
#include <algorithm>     // For std::clamp
#include <iostream>      // For printing functionality

#ifndef VECTOR_H
#define VECTOR_H

#ifndef M_PI
#define M_PI 3.14159265358979323846f
#endif

#define PI M_PI
#define Deg2Rad(Degree) ((Degree) * (PI / 180.f))
#define Rad2Deg(Radius) ((Radius) * (180.f / PI))

// --- Forward Declarations ---
struct Vector2;
struct Vector3;
struct Vector4;

// --- Vector2 Struct ---
struct Vector2 {
    float x, y;

    Vector2();
    Vector2(float x, float y);

    Vector2 operator+(const Vector2& other) const;
    Vector2 operator-(const Vector2& other) const;
    Vector2 operator*(float scalar) const;

    float Dot(const Vector2& other) const;
    float Length() const;
    Vector2 Normalized() const;

    void Print() const;
};

// --- Vector3 Struct ---
struct Vector3 {
    float x, y, z;

    Vector3();
    Vector3(float x, float y, float z);

    // Basic operators
    Vector3 operator+(const Vector3& other) const;
    Vector3 operator-(const Vector3& other) const;
    Vector3 operator*(const Vector3& other) const; // Component-wise multiplication
    Vector3 operator*(float scalar) const;
    Vector3& operator-=(const Vector3& other);
    Vector3& operator+=(const Vector3& other);

    // Advanced methods
    void Normalize();
    Vector3 Normalized() const;
    float Dot(const Vector3& other) const;
    Vector3 Cross(const Vector3& other) const;
    float Length() const;
    float Length2DSqr() const;
    float Length2D() const;
    bool IsVectorEmpty() const;

    // Linear interpolation
    Vector3 Lerp(const Vector3& target, float t) const;

    // Angle conversions (from pitch/yaw/roll to vectors)
    void AnglesToVectors(Vector3* pForward, Vector3* pRight = nullptr, Vector3* pUp = nullptr) const;

    // For printing
    void Print() const;
};

// --- Vector4 Struct ---
struct Vector4 {
    float x, y, z, w;

    Vector4();
    Vector4(float x, float y, float z, float w);
    Vector4(const Vector3& vec3, float w = 1.0f);

    Vector4 operator+(const Vector4& other) const;
    Vector4 operator-(const Vector4& other) const;
    Vector4 operator*(const Vector4& other) const; 
    Vector4 operator*(float scalar) const;

    float Dot(const Vector4& other) const;
    float Length() const;
    Vector4 Normalized() const;
    Vector3 ToVector3() const;

    void Print() const;
};

// Global operator overloads for convenience (e.g., scalar * vector)
inline Vector2 operator*(float scalar, const Vector2& d) { return d * scalar; }
inline Vector3 operator*(float scalar, const Vector3& d) { return d * scalar; }
inline Vector4 operator*(float scalar, const Vector4& d) { return d * scalar; }

#endif // VECTOR_H