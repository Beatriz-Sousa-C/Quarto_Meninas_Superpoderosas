// ===== header/Cylinder.h  (dono: Pessoa 1)
#pragma once
#include "Object.h"

class Cylinder : public Object {
public:
    Vector3 baseCenter;                         // centro da base
    Vector3 axis;                               // direção do eixo (unitária), da base para o topo
    float   height, radius;
    bool    hasCaps;                            // tampas (base e topo)
    Cylinder(const std::string& name, const Vector3& baseCenter, const Vector3& axis,
             float height, float radius, const Material& m, bool hasCaps = true);
    bool intersect(const Ray&, float, float, HitRecord&) const override;
    AABB bounds() const override;
    void transform(const Matrix4& M) override;  // só aceita similaridade
};
