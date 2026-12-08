// ===== header/Quad.h  (dono: Pessoa 1) — usado no piso texturizado
#pragma once
#include "Object.h"

// Paralelogramo finito: P = corner + s*edgeU + t*edgeV, com 0<=s<=1 e 0<=t<=1.
// (s, t) viram diretamente as coordenadas de textura (u, v).
class Quad : public Object {
public:
    Vector3 corner, edgeU, edgeV;
    Quad(const std::string& name, const Vector3& corner,
              const Vector3& edgeU, const Vector3& edgeV, const Material& m);
    bool intersect(const Ray&, float, float, HitRecord&) const override;
    AABB bounds() const override;
    void transform(const Matrix4& M) override;  // aceita qualquer transformação afim
};
