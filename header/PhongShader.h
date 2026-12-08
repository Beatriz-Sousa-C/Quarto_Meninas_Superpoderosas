// ===== header/PhongShader.h  (dono: Pessoa 2)
#pragma once
#include "Scene.h"

class PhongShader {
public:
    float eps = 1e-4f;
    Color shade(const Scene& scene, const Ray& ray, const HitRecord& hit) const;
    bool  isInShadow(const Scene& scene, const Vector3& P, const Vector3& N,
                     const Light& light) const;
    Color diffuseAt(const HitRecord& hit) const;  // kd, ou a cor da textura em (u, v)
};
