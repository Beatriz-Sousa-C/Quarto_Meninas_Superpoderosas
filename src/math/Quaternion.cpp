// Quaternion.cpp  (dono: Pessoa 2)
//
// Texto do professor "Rotações Usando Quatérnios":
//   q = (v, w) = vx i + vy j + vz k + w        (eq. 1)
//   q* = (-v, w)                              (eq. 2)
//   Quatérnio unitário: q = (sen(θ) u, cos(θ)), com u unitário   (eq. 4)
//   Rotação de um vetor/ponto em torno de um eixo QUE PASSA PELA ORIGEM:
//       qs = q ⋄ qe ⋄ q*                       (eq. 18, "caixa-preta 2")
//   Essa conta gira de 2θ. Para girar θ, o quatérnio usa θ/2.
#include "Quaternion.h"
#include <cmath>

Quaternion::Quaternion(const Vector3& v, float w) : v(v), w(w)
{
}

// q = (sen(θ/2) u, cos(θ/2)). É unitário: sen^2 + cos^2 = 1 (eq. 5).
Quaternion Quaternion::fromAxisAngle(const Vector3& axis, float degrees)
{
    const float PI   = 3.14159265358979f;
    float halfAngle  = degrees * PI / 180.f / 2.f;     // graus -> radianos, e metade (θ/2)
    Vector3 u        = axis.normalized();              // eixo PRECISA ser unitário
    return Quaternion(u * std::sin(halfAngle), std::cos(halfAngle));
}

// Operação entre dois quatérnios (eq. 11):
//   qL ⋄ qR = ( vL x vR + wL vR + vL wR ,  -vL·vR + wL wR )
// Vem de distribuir o produto e usar i⋄j = k, j⋄k = i, k⋄i = j, i⋄i = j⋄j = k⋄k = -1.
Quaternion Quaternion::operator*(const Quaternion& qR) const
{
    Vector3 vectorPart = v.cross(qR.v) + qR.v * w + v * qR.w;
    float   scalarPart = -v.dot(qR.v) + w * qR.w;
    return Quaternion(vectorPart, scalarPart);
}

Quaternion Quaternion::conjugate() const
{
    return Quaternion(-v, w);
}

// Um vetor (ou ponto) p vira o quatérnio qe = (p, 0) (parte escalar nula).
// qs = q ⋄ (qe ⋄ q*); a parte vetorial de qs é o vetor girado.
Vector3 Quaternion::rotate(const Vector3& p) const
{
    Quaternion qe(p, 0.f);
    Quaternion qs = (*this) * (qe * conjugate());
    return qs.v;
}

// Matriz da caixa-preta 2 (eq. 27), com q = (vqx, vqy, vqz, wq) unitário.
// É o produto das matrizes QL (de q) e QR (de q*) das eqs. 12 e 13.
// Como q é unitário, o termo (4,4) vale vqx^2 + vqy^2 + vqz^2 + wq^2 = 1:
// a matriz serve para pontos (w = 1) e vetores (w = 0).
Matrix4 Quaternion::toMatrix() const
{
    float x = v.x, y = v.y, z = v.z;
    Matrix4 R;                                          // começa como identidade
    R.m[0][0] =  x*x - y*y - z*z + w*w;
    R.m[0][1] =  2*x*y - 2*z*w;
    R.m[0][2] =  2*x*z + 2*y*w;
    R.m[1][0] =  2*x*y + 2*z*w;
    R.m[1][1] = -x*x + y*y - z*z + w*w;
    R.m[1][2] =  2*y*z - 2*x*w;
    R.m[2][0] =  2*x*z - 2*y*w;
    R.m[2][1] =  2*y*z + 2*x*w;
    R.m[2][2] = -x*x - y*y + z*z + w*w;
    return R;
}
