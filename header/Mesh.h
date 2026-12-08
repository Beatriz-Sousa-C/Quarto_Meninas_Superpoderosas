// ===== header/Mesh.h  (dono: Pessoa 1)
#pragma once
#include <memory>
#include <vector>
#include "Object.h"

class Mesh : public Object {
public:
    struct Face { int a, b, c; Vector3 normal; }; // índices em vertices; ordem anti-horária vista de fora
    std::vector<Vector3> vertices;
    std::vector<Face>    faces;
    AABB                 box;                   // recalculada em recomputeNormalsAndBounds()

    bool intersect(const Ray&, float, float, HitRecord&) const override;
    AABB bounds() const override;
    void transform(const Matrix4& M) override;  // aceita QUALQUER afim (cisalhamento, espelho...)
    void recomputeNormalsAndBounds();
    void flipFaces();                           // troca b <-> c; chamado após espelho (det < 0)

    // Cubo unitário [0,1]^3 com 8 vértices e 12 triângulos.
    static std::shared_ptr<Mesh> unitBox(const std::string& name, const Material& m);
    // unitBox -> escala(size) -> translação(minCorner). Usa Matrix4 (Pessoa 2).
    static std::shared_ptr<Mesh> boxAt(const std::string& name, const Material& m,
                                       const Vector3& minCorner, const Vector3& size);
};
