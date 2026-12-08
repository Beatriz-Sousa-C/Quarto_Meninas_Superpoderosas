// Mesh.cpp  (dono: Pessoa 1)
//
// Malha de triângulos: lista de vértices + lista de faces. Cada face guarda
// os índices (a, b, c) dos seus 3 vértices em ordem ANTI-HORÁRIA vista de fora,
// para que a regra da mão direita dê a normal apontando para fora.
// Mesh::transform() fica em src/math/ObjectTransforms.cpp (Pessoa 2).
#include "Mesh.h"
#include <cmath>

// Interseção raio / triângulo P1-P2-P3 (aulas 08 a 11 e o texto
// "Validação de um ponto de interseção raio/triângulo", Prof. Creto).
//   1) r1 = P2 - P1,  r2 = P3 - P1,  N = r1 x r2,  n = N/||N||,  ||N|| = 2 At
//   2) Plano do triângulo: tI = -((P0 - P1)·n) / (dr·n),  PI = P0 + tI dr
//   3) Coordenadas baricêntricas de PI, com v = PI - P1 (base dual de r1, r2):
//        c1 = v·(r2 x n) / 2At,   c2 = v·(n x r1) / 2At,   c3 = 1 - (c1 + c2)
//      PI está dentro do triângulo se c1, c2 e c3 forem todos >= 0.
// Devolve true e preenche tOut se o raio acerta o triângulo com tMin < t < tMax.
static bool intersectTriangle(const Vector3& P1, const Vector3& P2, const Vector3& P3,
                              const Vector3& n, const Ray& ray,
                              float tMin, float tMax, float& tOut)
{
    float drDotN = ray.direction.dot(n);
    if (std::fabs(drDotN) < 1e-8f) return false;      // raio paralelo ao plano

    float tI = -(ray.origin - P1).dot(n) / drDotN;    // eq. (5) do texto do professor
    if (tI <= tMin || tI >= tMax) return false;

    Vector3 r1 = P2 - P1;
    Vector3 r2 = P3 - P1;
    float twoArea = r1.cross(r2).dot(n);               // = ||N|| = 2 At
    if (twoArea < 1e-12f) return false;                // triângulo degenerado

    Vector3 v  = ray.at(tI) - P1;                      // v = PI - P1
    float   c1 = v.dot(r2.cross(n)) / twoArea;
    float   c2 = v.dot(n.cross(r1)) / twoArea;
    float   c3 = 1.f - (c1 + c2);
    if (c1 < 0.f || c2 < 0.f || c3 < 0.f) return false;   // PI fora do triângulo

    tOut = tI;
    return true;
}

// Percorre todos os triângulos e guarda o mais próximo (menor t válido).
bool Mesh::intersect(const Ray& ray, float tMin, float tMax, HitRecord& hit) const
{
    // Aceleração: se o raio nem passa pela caixa envolvente, não há o que testar.
    if (!box.hitByRay(ray, tMin, tMax)) return false;

    bool  found   = false;
    float closest = tMax;
    for (const Face& face : faces) {
        float t;
        if (intersectTriangle(vertices[face.a], vertices[face.b], vertices[face.c],
                              face.normal, ray, tMin, closest, t)) {
            found      = true;
            closest    = t;           // daqui em diante só aceita triângulos mais perto
            hit.t      = t;
            hit.point  = ray.at(t);
            hit.normal = face.normal;
        }
    }
    if (found) {
        hit.material = &material;
        hit.object   = this;
    }
    return found;
}

AABB Mesh::bounds() const
{
    return box;
}

// Recalcula a normal de cada face e a caixa envolvente.
// Precisa ser chamada sempre que os vértices mudam (depois de transform()).
void Mesh::recomputeNormalsAndBounds()
{
    for (Face& face : faces) {
        Vector3 A = vertices[face.a];
        Vector3 B = vertices[face.b];
        Vector3 C = vertices[face.c];
        // Regra da mão direita: N = (B - A) x (C - A). Com a ordem anti-horária
        // vista de fora, N aponta para fora.
        face.normal = (B - A).cross(C - A).normalized();
    }
    box = AABB();
    for (const Vector3& p : vertices) {
        box.expand(p);
    }
}

// Troca b <-> c em cada face: a ordem passa de anti-horária para horária.
// Usado depois de um espelho (det < 0), que inverte a orientação dos triângulos;
// trocando de novo, a normal volta a apontar para fora.
// (Quem chama depois o recomputeNormalsAndBounds é o transform() da Pessoa 2.)
void Mesh::flipFaces()
{
    for (Face& face : faces) {
        int temp = face.b;
        face.b   = face.c;
        face.c   = temp;
    }
}

// Cubo unitário [0,1]^3: 8 vértices e 12 triângulos (2 por face do cubo).
//
//        v7-------v6          y
//       /|        /|          |
//      v3-------v2 |          +--- x
//      | v4-----|-v5         /
//      |/       |/          z
//      v0-------v1
std::shared_ptr<Mesh> Mesh::unitBox(const std::string& name, const Material& m)
{
    std::shared_ptr<Mesh> mesh = std::make_shared<Mesh>();
    mesh->name     = name;
    mesh->material = m;
    mesh->vertices = {
        Vector3(0, 0, 0), Vector3(1, 0, 0), Vector3(1, 1, 0), Vector3(0, 1, 0),   // v0..v3 (z = 0)
        Vector3(0, 0, 1), Vector3(1, 0, 1), Vector3(1, 1, 1), Vector3(0, 1, 1)    // v4..v7 (z = 1)
    };
    // Faces anti-horárias vistas de FORA do cubo (a normal é preenchida depois).
    mesh->faces = {
        {0, 2, 1, Vector3()}, {0, 3, 2, Vector3()},   // z = 0 (trás),     normal (0, 0,-1)
        {4, 5, 6, Vector3()}, {4, 6, 7, Vector3()},   // z = 1 (frente),   normal (0, 0, 1)
        {0, 4, 7, Vector3()}, {0, 7, 3, Vector3()},   // x = 0 (esquerda), normal (-1, 0, 0)
        {1, 2, 6, Vector3()}, {1, 6, 5, Vector3()},   // x = 1 (direita),  normal (1, 0, 0)
        {0, 1, 5, Vector3()}, {0, 5, 4, Vector3()},   // y = 0 (baixo),    normal (0,-1, 0)
        {3, 7, 6, Vector3()}, {3, 6, 2, Vector3()}    // y = 1 (cima),     normal (0, 1, 0)
    };
    mesh->recomputeNormalsAndBounds();
    return mesh;
}

// Caixa com canto mínimo minCorner e dimensões size.
//
// VERSÃO DO CONTRATO (usar quando a Matrix4 da Pessoa 2 estiver pronta):
//     mesh->transform(Matrix4::scale(size.x, size.y, size.z));               // 1º escala o cubo unitário
//     mesh->transform(Matrix4::translation(minCorner.x, minCorner.y, minCorner.z)); // 2º leva para o lugar
// Enquanto isso, fazemos a mesma conta direto nos vértices (é exatamente o que
// as duas matrizes fazem): p' = minCorner + (size.x p.x, size.y p.y, size.z p.z).
std::shared_ptr<Mesh> Mesh::boxAt(const std::string& name, const Material& m,
                                  const Vector3& minCorner, const Vector3& size)
{
    std::shared_ptr<Mesh> mesh = unitBox(name, m);
    for (Vector3& p : mesh->vertices) {
        p = Vector3(minCorner.x + size.x * p.x,
                    minCorner.y + size.y * p.y,
                    minCorner.z + size.z * p.z);
    }
    mesh->recomputeNormalsAndBounds();
    return mesh;
}
