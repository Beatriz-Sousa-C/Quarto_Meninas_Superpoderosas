// ===== header/Cone.h  (dono: Pessoa 1)
#pragma once
#include "Object.h"

class Cone : public Object {
public:
    Vector3 baseCenter;                         // centro da base
    Vector3 axis;                               // unitário, da base para o vértice
    float   height, radius;                     // vértice V = baseCenter + height * axis
    bool    hasBase;                            // false na cúpula do abajur (aberta embaixo)
    Cone(const std::string& name, const Vector3& baseCenter, const Vector3& axis,
         float height, float radius, const Material& m, bool hasBase = true);
    bool intersect(const Ray&, float, float, HitRecord&) const override;
    AABB bounds() const override;
    void transform(const Matrix4& M) override;  // só aceita similaridade
};
