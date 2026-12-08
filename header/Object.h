// ===== header/Object.h  (compartilhado)
#pragma once
#include <string>
#include "Ray.h"
#include "HitRecord.h"
#include "AABB.h"

class Matrix4;

class Object {
public:
    std::string name;                           // ex.: "cadeira_espelhada_assento" (usado no pick)
    Material    material;
    virtual ~Object() = default;
    // Preenche hit e devolve true se houver interseção com tMin < t < tMax.
    virtual bool intersect(const Ray& ray, float tMin, float tMax, HitRecord& hit) const = 0;
    virtual AABB bounds() const = 0;            // caixa envolvente em coordenadas do mundo
    // Implementações de transform() ficam TODAS em src/math/ObjectTransforms.cpp (dono: Pessoa 2).
    virtual void transform(const Matrix4& M) = 0;
};
