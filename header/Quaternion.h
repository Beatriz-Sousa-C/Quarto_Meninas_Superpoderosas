// ===== header/Quaternion.h  (dono: Pessoa 2)
#pragma once
#include "Vector3.h"
#include "Matrix4.h"

class Quaternion {
public:
    float w, x, y, z;                           // q = w + x i + y j + z k
    Quaternion(float w, float x, float y, float z);
    static Quaternion fromAxisAngle(const Vector3& axis, float degrees); // (cos(θ/2), sen(θ/2) n)
    Quaternion operator*(const Quaternion& q) const;  // produto de Hamilton
    Quaternion conjugate() const;
    Vector3    rotate(const Vector3& v) const;  // q * (0, v) * q^-1  (usado nos testes)
    Matrix4    toMatrix() const;                // matriz de rotação equivalente
};
