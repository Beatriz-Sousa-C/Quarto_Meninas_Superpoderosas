// ===== header/Mesh.h  (dono: Pessoa 1)
// CONTRATO ALTERADO em 08/12/2026: a malha passou a seguir a estrutura da aula
// (lista de vértices + lista de arestas + lista de faces; cada face aponta para
// 3 arestas). Ver docs/memoria_pessoa1.md, seção "Mudanças no contrato".
// CONTRATO v4 (08/12/2026): + recomputeBounds(); o transform() passa a levar as
// normais com a matriz (M^-1)^T do professor (ver docs/memoria_pessoa2.md).
#pragma once
#include <memory>
#include <vector>
#include "Object.h"

class Mesh : public Object {
public:
    // Aresta: índices dos seus 2 vértices na lista de vértices.
    struct Edge { int v1, v2; };
    // Face triangular: índices das suas 3 arestas na lista de arestas, listadas
    // em sequência ANTI-HORÁRIA vista de fora (como na aula 08-11).
    struct Face { int e1, e2, e3; Vector3 normal; };

    std::vector<Vector3> vertices;              // lista de vértices
    std::vector<Edge>    edges;                 // lista de arestas
    std::vector<Face>    faces;                 // lista de faces
    AABB                 box;                   // recalculada em recomputeNormalsAndBounds()

    bool intersect(const Ray&, float, float, HitRecord&) const override;
    AABB bounds() const override;
    void transform(const Matrix4& M) override;  // aceita QUALQUER afim (cisalhamento, espelho...)
    void recomputeNormalsAndBounds();           // normais pela regra da mão direita + caixa
    void recomputeBounds();                     // (v4) só a caixa envolvente
    void flipFaces();                           // troca e1 <-> e2; chamado após espelho (det < 0)

    // Algoritmo do professor: a partir das arestas da face, acha os vértices
    // V1 (comum às arestas 1 e 2), V2 e V3 em ordem anti-horária.
    void faceVertices(const Face& face, int& v1, int& v2, int& v3) const;
    // Acrescenta o triângulo a -> b -> c (anti-horário visto de fora),
    // criando as arestas que ainda não existem.
    void addTriangle(int a, int b, int c);
    // Índice da aresta {v1, v2} na lista; cria a aresta se ela não existir.
    int  findOrAddEdge(int v1, int v2);

    // Cubo unitário [0,1]^3: 8 vértices, 18 arestas e 12 triângulos.
    static std::shared_ptr<Mesh> unitBox(const std::string& name, const Material& m);
    // unitBox -> escala(size) -> translação(minCorner). Usa Matrix4 (Pessoa 2).
    static std::shared_ptr<Mesh> boxAt(const std::string& name, const Material& m,
                                       const Vector3& minCorner, const Vector3& size);
};
