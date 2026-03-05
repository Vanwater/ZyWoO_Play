#include "Vector.h"
#include <Windows.h>
const float EPSILON = 1e-6f;

// --- Vector2 Implementations ---
Vector2::Vector2() : x(0.0f), y(0.0f) {}
Vector2::Vector2(float x, float y) : x(x), y(y) {}

Vector2 Vector2::operator+(const Vector2& other) const {
    return Vector2(x + other.x, y + other.y);
}

Vector2 Vector2::operator-(const Vector2& other) const {
    return Vector2(x - other.x, y - other.y);
}

Vector2 Vector2::operator*(float scalar) const {
    return Vector2(x * scalar, y * scalar);
}

float Vector2::Dot(const Vector2& other) const {
    return x * other.x + y * other.y;
}

float Vector2::Length() const {
    return std::sqrt(x * x + y * y);
}

Vector2 Vector2::Normalized() const {
    float len = Length();
    if (len > EPSILON) {
        return Vector2(x / len, y / len);
    }
    return *this;
}

void Vector2::Print() const {
    std::cout << "Vector2(" << x << ", " << y << ")" << std::endl;
}

// --- Vector3 Implementations ---
Vector3::Vector3() : x(0.0f), y(0.0f), z(0.0f) {}
Vector3::Vector3(float x, float y, float z) : x(x), y(y), z(z) {}

Vector3 Vector3::operator+(const Vector3& other) const {
    return Vector3(x + other.x, y + other.y, z + other.z);
}

Vector3 Vector3::operator-(const Vector3& other) const {
    return Vector3(x - other.x, y - other.y, z - other.z);
}

Vector3 Vector3::operator*(const Vector3& other) const {
    return Vector3(x * other.x, y * other.y, z * other.z);
}

Vector3 Vector3::operator*(float scalar) const {
    return Vector3(x * scalar, y * scalar, z * scalar);
}

Vector3& Vector3::operator-=(const Vector3& other) {
    x -= other.x;
    y -= other.y;
    z -= other.z;
    return *this;
}

Vector3& Vector3::operator+=(const Vector3& other) {
    x += other.x;
    y += other.y;
    z += other.z;
    return *this;
}

float Vector3::Length() const {
    return std::sqrt(x * x + y * y + z * z);
}

float Vector3::Length2DSqr() const {
    return (x * x + y * y);
}

float Vector3::Length2D() const {
    return std::sqrt(Length2DSqr());
}

void Vector3::Normalize() {
    float length = Length();
    if (length > EPSILON) {
        x /= length;
        y /= length;
        z /= length;
    }
    else {
        x = y = z = 0.0f;
    }
}

Vector3 Vector3::Normalized() const {
    Vector3 temp = *this;
    temp.Normalize();
    return temp;
}

float Vector3::Dot(const Vector3& other) const {
    return x * other.x + y * other.y + z * other.z;
}

Vector3 Vector3::Cross(const Vector3& other) const {
    return Vector3(
        y * other.z - z * other.y,
        z * other.x - x * other.z,
        x * other.y - y * other.x
    );
}

bool Vector3::IsVectorEmpty() const {
    return (std::fabs(x) < EPSILON && std::fabs(y) < EPSILON && std::fabs(z) < EPSILON);
}

Vector3 Vector3::Lerp(const Vector3& target, float t) const {
    t = std::clamp(t, 0.0f, 1.0f);
    return *this + (target - *this) * t;
}

void Vector3::AnglesToVectors(Vector3* pForward, Vector3* pRight, Vector3* pUp) const {
    float flPitchSin, flPitchCos, flYawSin, flYawCos, flRollSin, flRollCos;

    // Use standard library functions instead of DirectXMath for portability
    flPitchCos = std::cos(Deg2Rad(x));
    flPitchSin = std::sin(Deg2Rad(x));
    flYawCos = std::cos(Deg2Rad(y));
    flYawSin = std::sin(Deg2Rad(y));
    flRollCos = std::cos(Deg2Rad(z));
    flRollSin = std::sin(Deg2Rad(z));

    if (pForward) {
        pForward->x = flPitchCos * flYawCos;
        pForward->y = flPitchCos * flYawSin;
        pForward->z = -flPitchSin;
        pForward->Normalize();
    }

    if (pRight) {
        pRight->x = -flRollSin * flPitchSin * flYawCos + flRollCos * flYawSin;
        pRight->y = -flRollSin * flPitchSin * flYawSin - flRollCos * flYawCos;
        pRight->z = -flRollSin * flPitchCos;
        pRight->Normalize();
    }

    if (pUp) {
        pUp->x = flRollCos * flPitchSin * flYawCos + flRollSin * flYawSin;
        pUp->y = flRollCos * flPitchSin * flYawSin - flRollSin * flYawCos;
        pUp->z = flRollCos * flPitchCos;
        pUp->Normalize();
    }
}

void Vector3::Print() const {
    std::cout << "Vector3(" << x << ", " << y << ", " << z << ")" << std::endl;
}

// --- Vector4 Implementations ---
Vector4::Vector4() : x(0.0f), y(0.0f), z(0.0f), w(0.0f) {}
Vector4::Vector4(float x, float y, float z, float w) : x(x), y(y), z(z), w(w) {}
Vector4::Vector4(const Vector3& vec3, float w) : x(vec3.x), y(vec3.y), z(vec3.z), w(w) {}

Vector4 Vector4::operator+(const Vector4& other) const {
    return Vector4(x + other.x, y + other.y, z + other.z, w + other.w);
}

Vector4 Vector4::operator-(const Vector4& other) const {
    return Vector4(x - other.x, y - other.y, z - other.z, w - other.w);
}

Vector4 Vector4::operator*(const Vector4& other) const {
    return Vector4(x * other.x, y * other.y, z * other.z, w * other.w);
}

Vector4 Vector4::operator*(float scalar) const {
    return Vector4(x * scalar, y * scalar, z * scalar, w * scalar);
}

float Vector4::Dot(const Vector4& other) const {
    return x * other.x + y * other.y + z * other.z + w * other.w;
}

float Vector4::Length() const {
    return std::sqrt(x * x + y * y + z * z + w * w);
}

Vector4 Vector4::Normalized() const {
    float len = Length();
    if (len > EPSILON) {
        return Vector4(x / len, y / len, z / len, w / len);
    }
    return *this;
}

Vector3 Vector4::ToVector3() const {
    return Vector3(x, y, z);
}

void Vector4::Print() const {
    std::cout << "Vector4(" << x << ", " << y << ", " << z << ", " << w << ")" << std::endl;
}