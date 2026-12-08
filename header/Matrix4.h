// ===== header/Matrix4.h  (dono: Pessoa 2)
// CONTRATO v4 (08/12/2026): + normalMatrix().
#pragma once
#include "Vector3.h"

// Matriz 4x4 em coordenadas homogêneas. m[linha][coluna].
// Composição: (A * B) aplicada a p = A(B(p)) -> B é aplicada primeiro.
class Matrix4 {
public:
    float m[4][4];
    Matrix4();                                  // identidade
    Matrix4 operator*(const Matrix4& B) const;
    Vector3 applyToPoint (const Vector3& p) const;   // w = 1 (translação afeta)
    Vector3 applyToVector(const Vector3& v) const;   // w = 0 (translação não afeta)
    float   determinant3x3() const;             // < 0 => a transformação espelha
    // (v4) Matriz das normais do professor: (M^-1)^T no bloco 3x3; última linha e
    // coluna da identidade. n' = normalMatrix().applyToVector(n), depois normalizar.
    Matrix4 normalMatrix() const;
    bool    isSimilarity(float& uniformScale) const; // só rotação/translação/espelho/escala uniforme?

    static Matrix4 translation(float tx, float ty, float tz);
    static Matrix4 scale(float sx, float sy, float sz);
    static Matrix4 rotationX(float degrees);
    static Matrix4 rotationY(float degrees);
    static Matrix4 rotationZ(float degrees);
    // Eixo arbitrário que passa por pointOnAxis, via quatérnio: T(P) * R(q) * T(-P)
    static Matrix4 rotationAroundAxis(const Vector3& pointOnAxis,
                                      const Vector3& axisDirection, float degrees);
    // x' = x + xy*y + xz*z ;  y' = yx*x + y + yz*z ;  z' = zx*x + zy*y + z
    static Matrix4 shear(float xy, float xz, float yx, float yz, float zx, float zy);
    // Espelho no plano (ponto P0, normal n):  T(P0) * (I - 2 n n^T) * T(-P0)
    static Matrix4 mirror(const Vector3& pointOnPlane, const Vector3& planeNormal);
};
