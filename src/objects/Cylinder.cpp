// Cylinder.cpp  (dono: Pessoa 1)
//
// Cilindro da aula 6: Cilindro(Cb, dc, R, H)
//   Cb = centro da base, dc = direção do eixo (unitária), R = raio, H = altura.
//   No código: Cb = baseCenter, dc = axis, R = radius, H = height.
//   Centro do topo: Ct = Cb + H dc.
// O transform() fica em src/math/ObjectTransforms.cpp (Pessoa 2).
#include "Cylinder.h"
#include <cmath>

Cylinder::Cylinder(const std::string& name, const Vector3& baseCenter, const Vector3& axis,
                   float height, float radius, const Material& m, bool hasCaps)
    : baseCenter(baseCenter), axis(axis.normalized()), height(height), radius(radius),
      hasCaps(hasCaps)
{
    this->name     = name;
    this->material = m;
}

// Superfície lateral (aula 6).
// Seja M = I - dc dc^T a matriz que tira de um vetor a componente na direção
// do eixo: M x = x - (x·dc) dc. Para um ponto P, o vetor BP (do eixo até P,
// perpendicular ao eixo) é BP = M w, com w = P - Cb. P está na lateral se
// ||BP||^2 - R^2 = 0. Com P = P0 + t dr e w = P0 - Cb:
//   a = (M dr)·(M dr),   b = 2 (M w)·(M dr),   c = (M w)·(M w) - R^2
// (Projetar no plano perpendicular ao eixo transforma o cilindro num círculo 2D.)
// Validade: o ponto só vale se estiver entre a base e o topo: 0 <= (P - Cb)·dc <= H.
static bool hitSide(const Cylinder& cyl, const Ray& ray, float tMin, float& closest,
                    HitRecord& hit)
{
    Vector3 w   = ray.origin - cyl.baseCenter;                       // w = P0 - Cb
    Vector3 Mdr = ray.direction - cyl.axis * ray.direction.dot(cyl.axis);   // M dr
    Vector3 Mw  = w - cyl.axis * w.dot(cyl.axis);                    // M w

    float a = Mdr.dot(Mdr);
    if (a < 1e-8f) return false;            // raio paralelo ao eixo: só as tampas
    float b = 2.f * Mw.dot(Mdr);
    float c = Mw.dot(Mw) - cyl.radius * cyl.radius;
    float delta = b * b - 4.f * a * c;
    if (delta < 0.f) return false;

    float roots[2] = { (-b - std::sqrt(delta)) / (2.f * a),          // menor raiz primeiro
                       (-b + std::sqrt(delta)) / (2.f * a) };
    for (int i = 0; i < 2; i++) {
        float t = roots[i];
        if (t <= tMin || t >= closest) continue;
        Vector3 P = ray.at(t);
        float heightAlongAxis = (P - cyl.baseCenter).dot(cyl.axis);  // (P - Cb)·dc
        if (heightAlongAxis < 0.f || heightAlongAxis > cyl.height) continue;  // fora do corpo
        Vector3 CbP = P - cyl.baseCenter;
        closest    = t;
        hit.t      = t;
        hit.point  = P;
        hit.normal = (CbP - cyl.axis * CbP.dot(cyl.axis)).normalized();   // n = M (P - Cb) / R
        return true;
    }
    return false;
}

// Tampa = disco: interseção com o plano da tampa + teste ||P - centro|| <= R.
//   Plano por C com normal n:  (P - C)·n = 0  =>  t = (C - P0)·n / (dr·n)
static bool hitCap(const Vector3& center, const Vector3& normal, float radius,
                   const Ray& ray, float tMin, float& closest, HitRecord& hit)
{
    float drDotN = ray.direction.dot(normal);
    if (std::fabs(drDotN) < 1e-8f) return false;      // raio paralelo à tampa
    float t = (center - ray.origin).dot(normal) / drDotN;
    if (t <= tMin || t >= closest) return false;
    Vector3 P = ray.at(t);
    if ((P - center).length() > radius) return false; // fora do disco
    closest    = t;
    hit.t      = t;
    hit.point  = P;
    hit.normal = normal;
    return true;
}

// Testa lateral e tampas e fica com o menor t válido. Cada teste só aceita
// t menor que "closest", então o último que acertar é o mais próximo.
bool Cylinder::intersect(const Ray& ray, float tMin, float tMax, HitRecord& hit) const
{
    float closest = tMax;
    bool  found   = hitSide(*this, ray, tMin, closest, hit);
    if (hasCaps) {
        Vector3 topCenter = baseCenter + axis * height;                         // Ct = Cb + H dc
        if (hitCap(baseCenter, -axis, radius, ray, tMin, closest, hit)) found = true;  // base: normal -dc
        if (hitCap(topCenter,   axis, radius, ray, tMin, closest, hit)) found = true;  // topo: normal +dc
    }
    if (found) {
        hit.material = &material;
        hit.object   = this;
    }
    return found;
}

// Caixa envolvente exata: a caixa dos dois discos (base e topo).
// Um disco de raio R com normal dc se estende, na direção do eixo x do mundo,
// R sen(ângulo entre dc e x) = R sqrt(1 - dc.x^2). O mesmo vale para y e z.
// Ex.: tapete (eixo y): estende R em x e z e 0 em y.
AABB Cylinder::bounds() const
{
    Vector3 extent(radius * std::sqrt(std::fmax(0.f, 1.f - axis.x * axis.x)),
                   radius * std::sqrt(std::fmax(0.f, 1.f - axis.y * axis.y)),
                   radius * std::sqrt(std::fmax(0.f, 1.f - axis.z * axis.z)));
    Vector3 topCenter = baseCenter + axis * height;
    AABB box;
    box.expand(baseCenter - extent);
    box.expand(baseCenter + extent);
    box.expand(topCenter - extent);
    box.expand(topCenter + extent);
    return box;
}
