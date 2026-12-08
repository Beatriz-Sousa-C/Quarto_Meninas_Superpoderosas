// Sphere.cpp  (dono: Pessoa 1) — adaptada da esfera do professor.
// Mudanças em relação ao esqueleto: name e material agora ficam na classe
// base Object; ganhou bounds(). O transform() fica em
// src/math/ObjectTransforms.cpp (Pessoa 2).
#include "Sphere.h"
#include <cmath>

Sphere::Sphere(const std::string& name, const Vector3& center, float radius, const Material& m)
    : center(center), radius(radius)
{
    this->name     = name;
    this->material = m;
}

// Interseção raio-esfera (fórmula do professor).
//   Raio:    P(t) = P0 + t dr
//   Esfera:  ||P - C||^2 = R^2
// Substituindo P(t), com oc = P0 - C:
//   (dr·dr) t^2 + 2 (oc·dr) t + (oc·oc - R^2) = 0
// O professor usa b/2 (hb = oc·dr), o que simplifica a fórmula de Bhaskara:
//   t = (-hb ± sqrt(hb^2 - a c)) / a
bool Sphere::intersect(const Ray& ray, float tMin, float tMax, HitRecord& hit) const
{
    Vector3 oc   = ray.origin - center;            // oc = P0 - C
    float   a    = ray.direction.dot(ray.direction);
    float   hb   = oc.dot(ray.direction);          // b/2
    float   c    = oc.dot(oc) - radius * radius;
    float   disc = hb * hb - a * c;                // discriminante (dividido por 4)
    if (disc < 0) return false;                    // o raio não toca a esfera

    float s = std::sqrt(disc);
    float t = (-hb - s) / a;                       // menor raiz: ponto de entrada
    if (t < tMin || t > tMax) {
        // A menor raiz não serve (ex.: o raio começa DENTRO da esfera e a
        // entrada ficou para trás). Testamos a maior raiz: o ponto de saída.
        t = (-hb + s) / a;
        if (t < tMin || t > tMax) return false;
    }

    hit.t        = t;
    hit.point    = ray.at(t);
    hit.normal   = (hit.point - center) / radius;  // n = (PI - C) / R, já unitária
    hit.material = &material;
    hit.object   = this;
    return true;
}

// Caixa envolvente: centro ± raio em cada eixo.
AABB Sphere::bounds() const
{
    Vector3 r(radius, radius, radius);
    return AABB(center - r, center + r);
}
