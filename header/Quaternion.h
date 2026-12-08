// ===== header/Quaternion.h  (dono: Pessoa 2)
// CONTRATO ALTERADO em 08/12/2026 (versão 3): o quatérnio segue a notação do texto
// "Rotações Usando Quatérnios" do professor: q = (v, w), parte vetorial v e parte
// escalar w. Antes era Quaternion(w, x, y, z). Ver docs/memoria_pessoa2.md.
#pragma once
#include "Vector3.h"
#include "Matrix4.h"

class Quaternion {
public:
    Vector3 v;                                  // parte vetorial: v = vx i + vy j + vz k
    float   w;                                  // parte escalar
    Quaternion(const Vector3& v, float w);
    // q = (sen(θ/2) u, cos(θ/2)), u = eixo normalizado: gira θ graus (eq. 4 com θ/2)
    static Quaternion fromAxisAngle(const Vector3& axis, float degrees);
    Quaternion operator*(const Quaternion& qR) const;   // operação ⋄ entre quatérnios (eq. 11)
    Quaternion conjugate() const;                       // q* = (-v, w) (eq. 2)
    Vector3    rotate(const Vector3& p) const;          // q ⋄ (p, 0) ⋄ q* (eq. 18; usado nos testes)
    Matrix4    toMatrix() const;                        // matriz da eq. 27 (caixa-preta 2)
};
