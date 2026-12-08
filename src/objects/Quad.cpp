// Quad.cpp  (dono: Pessoa 1) — usado no piso texturizado.
//
// Paralelogramo finito: P = C + s eU + t eV, com 0 <= s <= 1 e 0 <= t <= 1.
//   C = corner, eU = edgeU, eV = edgeV.
// (s, t) viram as coordenadas de textura (u, v) do ponto atingido.
// O transform() fica em src/math/ObjectTransforms.cpp (Pessoa 2).
#include "Quad.h"
#include <cmath>

Quad::Quad(const std::string& name, const Vector3& corner,
           const Vector3& edgeU, const Vector3& edgeV, const Material& m)
    : corner(corner), edgeU(edgeU), edgeV(edgeV)
{
    this->name     = name;
    this->material = m;
}

bool Quad::intersect(const Ray& ray, float tMin, float tMax, HitRecord& hit) const
{
    // 1) Plano do quad: passa por C e tem normal N = eU x eV
    //    (a ordem eU, eV decide o lado: no piso, (0,0,10) x (10,0,0) = (0,100,0), para cima).
    Vector3 N = edgeU.cross(edgeV);
    float drDotN = ray.direction.dot(N);
    if (std::fabs(drDotN) < 1e-8f) return false;            // raio paralelo ao plano

    float tHit = (corner - ray.origin).dot(N) / drDotN;     // t = (C - P0)·N / (dr·N)
    if (tHit <= tMin || tHit >= tMax) return false;
    Vector3 P = ray.at(tHit);

    // 2) Coordenadas (s, t) de P na base eU, eV (mesma ideia da base dual do triângulo):
    //    P - C = s eU + t eV
    //    fazendo "x eV" dos dois lados:  (P - C) x eV = s (eU x eV) = s N
    //    fazendo "eU x" dos dois lados:  eU x (P - C) = t (eU x eV) = t N
    //    e multiplicando escalarmente por N:  s = ((P-C) x eV)·N / N·N ,  t = (eU x (P-C))·N / N·N
    Vector3 CP     = P - corner;
    float   NN     = N.dot(N);
    float   sCoord = CP.cross(edgeV).dot(N) / NN;
    float   tCoord = edgeU.cross(CP).dot(N) / NN;
    if (sCoord < 0.f || sCoord > 1.f || tCoord < 0.f || tCoord > 1.f) return false;  // fora do quad

    hit.t        = tHit;
    hit.point    = P;
    hit.normal   = N.normalized();
    hit.u        = sCoord;     // fração ao longo de eU (no piso: ao longo de z)
    hit.v        = tCoord;     // fração ao longo de eV (no piso: ao longo de x)
    hit.material = &material;
    hit.object   = this;
    return true;
}

// Caixa envolvente: os 4 cantos do paralelogramo.
AABB Quad::bounds() const
{
    AABB box;
    box.expand(corner);
    box.expand(corner + edgeU);
    box.expand(corner + edgeV);
    box.expand(corner + edgeU + edgeV);
    return box;
}
