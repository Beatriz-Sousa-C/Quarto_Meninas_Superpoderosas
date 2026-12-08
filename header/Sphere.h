// ===== header/Sphere.h  (dono: Pessoa 1, já existe — adaptar)
#pragma once
#include "Object.h"

class Sphere : public Object {
public:
    Vector3 center;
    float   radius;
    Sphere(const std::string& name, const Vector3& center, float radius, const Material& m);
    bool intersect(const Ray&, float, float, HitRecord&) const override;
    AABB bounds() const override;
    void transform(const Matrix4& M) override;  // só aceita similaridade
};
