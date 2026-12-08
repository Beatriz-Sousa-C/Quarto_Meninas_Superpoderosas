// ===== header/AABB.h  (dono: Pessoa 1)
#pragma once
#include <limits>
#include "Vector3.h"
#include "Ray.h"

// Caixa envolvente alinhada aos eixos. Serve para:
//  (1) acelerar a malha: se o raio não acerta a caixa, não testa os triângulos;
//  (2) verificar o 1º octante: bounds().min precisa ter x, y, z >= 0.
class AABB {
public:
    Vector3 min, max;
    AABB();                                     // caixa "vazia": min = +inf, max = -inf
    AABB(const Vector3& min, const Vector3& max);
    void expand(const Vector3& p);              // aumenta a caixa para conter p
    bool hitByRay(const Ray& ray, float tMin, float tMax) const;  // método das placas (slabs)
};
