// Cone.cpp  (dono: Pessoa 1)
//
// Cone(Cb, dc, R, H): Cb = centro da base, dc = eixo unitário da base para o
// vértice, R = raio da base, H = altura. Vértice: V = Cb + H dc.
// No código: Cb = baseCenter, dc = axis, R = radius, H = height.
// O transform() fica em src/math/ObjectTransforms.cpp (Pessoa 2).
#include "Cone.h"
#include <cmath>

Cone::Cone(const std::string& name, const Vector3& baseCenter, const Vector3& axis,
           float height, float radius, const Material& m, bool hasBase)
    : baseCenter(baseCenter), axis(axis.normalized()), height(height), radius(radius),
      hasBase(hasBase)
{
    this->name     = name;
    this->material = m;
}

// Superfície lateral.
// Um ponto P está no cone se o vetor (P - V) faz o ângulo θ (meia-abertura)
// com o eixo. Pelo produto escalar: ((P - V)·dc)^2 = cos^2θ ||P - V||^2,
// com cos^2θ = H^2 / (H^2 + R^2) (triângulo de catetos H e R).
// Usamos cos^2θ (e não cosθ) para não precisar de raiz; o preço é que o
// quadrado aceita os dois lados do vértice: a equação descreve um cone DUPLO.
// Com P = P0 + t dr, w = P0 - V e dr unitário (dr·dr = 1):
//   a = (dr·dc)^2 - cos2
//   b = 2 [ (dr·dc)(w·dc) - cos2 (dr·w) ]
//   c = (w·dc)^2 - cos2 (w·w)
// Validade: 0 <= (P - Cb)·dc <= H. Isso elimina a folha de cima (acima do
// vértice, (P - Cb)·dc > H) e qualquer ponto abaixo da base.
static bool hitSide(const Cone& cone, const Ray& ray, float tMin, float& closest,
                    HitRecord& hit)
{
    Vector3 V    = cone.baseCenter + cone.axis * cone.height;      // vértice
    float   cos2 = (cone.height * cone.height)
                 / (cone.height * cone.height + cone.radius * cone.radius);
    Vector3 w    = ray.origin - V;                                 // w = P0 - V
    float   drDc = ray.direction.dot(cone.axis);
    float   wDc  = w.dot(cone.axis);

    float a = drDc * drDc - cos2;
    if (std::fabs(a) < 1e-8f) return false;   // raio paralelo a uma geratriz (caso raríssimo)
    float b = 2.f * (drDc * wDc - cos2 * ray.direction.dot(w));
    float c = wDc * wDc - cos2 * w.dot(w);
    float delta = b * b - 4.f * a * c;
    if (delta < 0.f) return false;

    float root1 = (-b - std::sqrt(delta)) / (2.f * a);
    float root2 = (-b + std::sqrt(delta)) / (2.f * a);
    float roots[2] = { std::fmin(root1, root2), std::fmax(root1, root2) };  // menor primeiro (a pode ser < 0)
    for (int i = 0; i < 2; i++) {
        float t = roots[i];
        if (t <= tMin || t >= closest) continue;
        Vector3 P   = ray.at(t);
        Vector3 CbP = P - cone.baseCenter;
        float heightAlongAxis = CbP.dot(cone.axis);                // (P - Cb)·dc
        if (heightAlongAxis < 0.f || heightAlongAxis > cone.height) continue;  // outra folha / abaixo
        // Normal: a geratriz (reta da borda da base até o vértice) anda -R na
        // direção radial e +H na direção do eixo. A normal é perpendicular a ela:
        // radial = componente de (P - Cb) perpendicular ao eixo, unitária;
        // N = normalize(radial H + dc R)   [confere: (radial H + dc R)·(-radial R + dc H) = 0]
        Vector3 radial = (CbP - cone.axis * heightAlongAxis).normalized();
        closest    = t;
        hit.t      = t;
        hit.point  = P;
        hit.normal = (radial * cone.height + cone.axis * cone.radius).normalized();
        return true;
    }
    return false;
}

// Base = disco (mesma conta da tampa do cilindro), normal -dc.
static bool hitBase(const Cone& cone, const Ray& ray, float tMin, float& closest,
                    HitRecord& hit)
{
    Vector3 normal = -cone.axis;
    float drDotN = ray.direction.dot(normal);
    if (std::fabs(drDotN) < 1e-8f) return false;
    float t = (cone.baseCenter - ray.origin).dot(normal) / drDotN;   // t = (Cb - P0)·n / (dr·n)
    if (t <= tMin || t >= closest) return false;
    Vector3 P = ray.at(t);
    if ((P - cone.baseCenter).length() > cone.radius) return false;
    closest    = t;
    hit.t      = t;
    hit.point  = P;
    hit.normal = normal;
    return true;
}

bool Cone::intersect(const Ray& ray, float tMin, float tMax, HitRecord& hit) const
{
    float closest = tMax;
    bool  found   = hitSide(*this, ray, tMin, closest, hit);
    // Na cúpula do abajur hasBase = false: a base aberta deixa o spot sair por baixo.
    if (hasBase && hitBase(*this, ray, tMin, closest, hit)) found = true;
    if (found) {
        hit.material = &material;
        hit.object   = this;
    }
    return found;
}

// Caixa envolvente: o disco da base (mesma conta do cilindro) + o vértice.
AABB Cone::bounds() const
{
    Vector3 extent(radius * std::sqrt(std::fmax(0.f, 1.f - axis.x * axis.x)),
                   radius * std::sqrt(std::fmax(0.f, 1.f - axis.y * axis.y)),
                   radius * std::sqrt(std::fmax(0.f, 1.f - axis.z * axis.z)));
    AABB box;
    box.expand(baseCenter - extent);
    box.expand(baseCenter + extent);
    box.expand(baseCenter + axis * height);   // vértice V
    return box;
}
