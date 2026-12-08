// test_geometry.cpp  (dono: Pessoa 1)
// Testes de aceitação da geometria. Cada teste imprime PASSOU ou FALHOU.
// Todos os raios têm dr unitário (o construtor do Ray normaliza).
#include <cmath>
#include <iostream>
#include <string>
#include "AABB.h"
#include "Sphere.h"
#include "Cylinder.h"
#include "Cone.h"
#include "Quad.h"
#include "Mesh.h"
#include "Texture.h"

#include "AssetsDir.h"

#ifndef ASSETS_DIR
#define ASSETS_DIR "assets"
#endif

static int failures = 0;
static const float INF = std::numeric_limits<float>::infinity();
static const float EPS = 1e-4f;      // tMin, como nos raios do Renderer

static bool nearly(float a, float b) { return std::fabs(a - b) < 1e-3f; }

static bool nearly(const Vector3& a, const Vector3& b)
{
    return nearly(a.x, b.x) && nearly(a.y, b.y) && nearly(a.z, b.z);
}

static void check(const std::string& name, bool ok)
{
    std::cout << (ok ? "PASSOU  " : "FALHOU  ") << name << "\n";
    if (!ok) failures++;
}

static void testSphere(const Material& m)
{
    Sphere s("esfera_teste", Vector3(5, 5, 5), 1.f, m);
    HitRecord h;
    bool hit = s.intersect(Ray(Vector3(5, 5, 0), Vector3(0, 0, 1)), EPS, INF, h);
    check("Esfera: t = 4 e normal (0,0,-1)",
          hit && nearly(h.t, 4.f) && nearly(h.normal, Vector3(0, 0, -1)));

    // Extra: raio que sai de DENTRO da esfera usa a segunda raiz.
    hit = s.intersect(Ray(Vector3(5, 5, 5), Vector3(0, 0, 1)), EPS, INF, h);
    check("Esfera (extra): raio de dentro -> t = 1 (segunda raiz)", hit && nearly(h.t, 1.f));
}

static void testCylinder(const Material& m)
{
    Cylinder c("cilindro_teste", Vector3(5, 0, 5), Vector3(0, 1, 0), 2.f, 1.f, m);
    HitRecord h;
    bool hit = c.intersect(Ray(Vector3(5, 1, 0), Vector3(0, 0, 1)), EPS, INF, h);
    check("Cilindro lateral: t = 4, P = (5,1,4), normal (0,0,-1)",
          hit && nearly(h.t, 4.f) && nearly(h.point, Vector3(5, 1, 4))
              && nearly(h.normal, Vector3(0, 0, -1)));

    hit = c.intersect(Ray(Vector3(5, 5, 5), Vector3(0, -1, 0)), EPS, INF, h);
    check("Cilindro tampa de cima: t = 3, normal (0,1,0)",
          hit && nearly(h.t, 3.f) && nearly(h.normal, Vector3(0, 1, 0)));

    // Extra: o tapete (eixo y) tem caixa envolvente sem coordenada negativa.
    Cylinder rug("tapete", Vector3(6, 0.01f, 6), Vector3(0, 1, 0), 0.02f, 1.6f, m);
    AABB b = rug.bounds();
    check("Cilindro (extra): bounds do tapete = (4.4,0.01,4.4)-(7.6,0.03,7.6)",
          nearly(b.min, Vector3(4.4f, 0.01f, 4.4f)) && nearly(b.max, Vector3(7.6f, 0.03f, 7.6f)));
}

static void testCone(const Material& m)
{
    Cone c("cone_teste", Vector3(5, 0, 5), Vector3(0, 1, 0), 2.f, 1.f, m);
    HitRecord h;
    bool hit = c.intersect(Ray(Vector3(5, 1, 0), Vector3(0, 0, 1)), EPS, INF, h);
    check("Cone: t = 4.5, normal (0, 0.447, -0.894)",
          hit && nearly(h.t, 4.5f) && nearly(h.normal, Vector3(0, 0.4472f, -0.8944f)));

    // Extra: raio subindo por baixo. Com base, para na base (t = 1);
    // sem base (cúpula do abajur), entra e bate na parede de dentro (raio 0.2 em y = 1.6).
    Ray fromBelow(Vector3(5.2f, -1, 5), Vector3(0, 1, 0));
    hit = c.intersect(fromBelow, EPS, INF, h);
    check("Cone (extra): com base, raio de baixo para em t = 1", hit && nearly(h.t, 1.f));
    Cone shade("cupula_teste", Vector3(5, 0, 5), Vector3(0, 1, 0), 2.f, 1.f, m, false);
    hit = shade.intersect(fromBelow, EPS, INF, h);
    check("Cone (extra): sem base, raio de baixo entra e para em t = 2.6", hit && nearly(h.t, 2.6f));
}

// sign = +1: toda normal aponta para fora do cubo unitário; sign = -1: para dentro.
static bool allNormalsOutward(const Mesh& cube, float sign)
{
    for (const Mesh::Face& f : cube.faces) {
        int v1, v2, v3;
        cube.faceVertices(f, v1, v2, v3);
        Vector3 centroid = (cube.vertices[v1] + cube.vertices[v2] + cube.vertices[v3]) / 3.f;
        if (sign * f.normal.dot(centroid - Vector3(0.5f, 0.5f, 0.5f)) <= 0.f) return false;
    }
    return true;
}

static void testMeshAndQuad(const Material& m)
{
    std::shared_ptr<Mesh> box = Mesh::boxAt("caixa_teste", m, Vector3(2, 2, 2), Vector3(1, 1, 1));
    HitRecord h;
    bool hit = box->intersect(Ray(Vector3(2.5f, 2.5f, 0), Vector3(0, 0, 1)), EPS, INF, h);
    check("Malha boxAt: t = 2, normal (0,0,-1)",
          hit && nearly(h.t, 2.f) && nearly(h.normal, Vector3(0, 0, -1)));

    Quad floor("piso", Vector3(0, 0, 0), Vector3(0, 0, 10), Vector3(10, 0, 0), m);
    hit = floor.intersect(Ray(Vector3(2, 5, 3), Vector3(0, -1, 0)), EPS, INF, h);
    check("Quad do piso: t = 5, u = 0.3, v = 0.2, normal (0,1,0)",
          hit && nearly(h.t, 5.f) && nearly(h.u, 0.3f) && nearly(h.v, 0.2f)
              && nearly(h.normal, Vector3(0, 1, 0)));

    // Toda normal da unitBox aponta para fora: n·(centroide da face - centro do cubo) > 0.
    std::shared_ptr<Mesh> cube = Mesh::unitBox("cubo_teste", m);
    check("unitBox: 8 vertices, 18 arestas e 12 faces",
          cube->vertices.size() == 8 && cube->edges.size() == 18 && cube->faces.size() == 12);
    check("unitBox: as 12 normais apontam para fora", allNormalsOutward(*cube, 1.f));

    // Extra: flipFaces + recomputeNormalsAndBounds deixa todas as normais para dentro.
    cube->flipFaces();
    cube->recomputeNormalsAndBounds();
    check("Malha (extra): depois de flipFaces as 12 normais apontam para dentro",
          allNormalsOutward(*cube, -1.f));

    // Extra: exemplo da aula. P1 = (0,0,0), P2 = (6,0,0), P3 = (0,3,0).
    // PI = (2,1,0) tem c1 = c2 = c3 = 1/3 (dentro); P' = (6,3,0) tem c3 = -1 (fora).
    Mesh tri;
    tri.vertices = { Vector3(0, 0, 0), Vector3(6, 0, 0), Vector3(0, 3, 0) };
    tri.addTriangle(0, 1, 2);
    tri.recomputeNormalsAndBounds();
    HitRecord th;
    bool inside  = tri.intersect(Ray(Vector3(2, 1, 5), Vector3(0, 0, -1)), EPS, INF, th);
    bool outside = tri.intersect(Ray(Vector3(6, 3, 5), Vector3(0, 0, -1)), EPS, INF, th);
    check("Malha (extra): exemplo da aula, PI = (2,1,0) dentro e P' = (6,3,0) fora",
          inside && !outside && nearly(tri.faces[0].normal, Vector3(0, 0, 1)));
}

static void testAABBAndTexture()
{
    AABB box(Vector3(0, 0, 0), Vector3(1, 1, 1));
    check("AABB: raio O = (2,2,2), dr = (1,0,0) nao acerta",
          !box.hitByRay(Ray(Vector3(2, 2, 2), Vector3(1, 0, 0)), EPS, INF));
    // Extra: raio paralelo a x e y (dr.x = dr.y = 0) que passa por dentro: 1/0 = infinito resolve.
    check("AABB (extra): raio paralelo aos eixos x e y, por dentro, acerta",
          box.hitByRay(Ray(Vector3(0.5f, 0.5f, -1), Vector3(0, 0, 1)), EPS, INF));

    Texture wood;
    bool loaded = wood.loadFromFile(findAssetsDir(ASSETS_DIR) + "/piso_madeira.png");
    wood.tilesU = wood.tilesV = 4.f;
    Color a = wood.sample(0.05f, 0.05f), b = wood.sample(0.30f, 0.30f);   // 0.30 = 0.05 + 1/4
    check("Textura (extra): carrega e repete 4x (sample(0.05) == sample(0.30))",
          loaded && nearly(a.r, b.r) && nearly(a.g, b.g) && nearly(a.b, b.b));
}

int main()
{
    Material m;
    testSphere(m);
    testCylinder(m);
    testCone(m);
    testMeshAndQuad(m);
    testAABBAndTexture();
    std::cout << (failures == 0 ? "\nTodos os testes PASSARAM.\n" : "\nHa testes que FALHARAM.\n");
    return failures == 0 ? 0 : 1;
}
