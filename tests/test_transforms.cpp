// test_transforms.cpp  (dono: Pessoa 2)
// Testes de aceitação das transformações, das luzes e do 1º octante.
// Cada teste imprime PASSOU ou FALHOU.
#include <cmath>
#include <iostream>
#include <limits>
#include <string>
#include "Matrix4.h"
#include "Quaternion.h"
#include "Mesh.h"
#include "Sphere.h"
#include "Cylinder.h"
#include "SpotLight.h"
#include "DirectionalLight.h"
#include "PointLight.h"
#include "PhongShader.h"
#include "OctantCheck.h"
#include "SceneBuilder.h"

#include "AssetsDir.h"

#ifndef ASSETS_DIR
#define ASSETS_DIR "assets"
#endif

static int failures = 0;

static bool nearly(float a, float b, float tol = 1e-4f) { return std::fabs(a - b) < tol; }

static bool nearly(const Vector3& a, const Vector3& b)
{
    return nearly(a.x, b.x) && nearly(a.y, b.y) && nearly(a.z, b.z);
}

static bool sameMatrix(const Matrix4& A, const Matrix4& B)
{
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            if (!nearly(A.m[i][j], B.m[i][j], 1e-5f)) return false;
    return true;
}

static void check(const std::string& name, bool ok)
{
    std::cout << (ok ? "PASSOU  " : "FALHOU  ") << name << "\n";
    if (!ok) failures++;
}

static void testBasicMatrices()
{
    Matrix4 T = Matrix4::translation(1, 2, 3);
    check("translation(1,2,3): ponto (0,0,0) -> (1,2,3) e vetor (0,0,1) nao muda",
          nearly(T.applyToPoint(Vector3(0, 0, 0)), Vector3(1, 2, 3))
              && nearly(T.applyToVector(Vector3(0, 0, 1)), Vector3(0, 0, 1)));
    check("rotationZ(90): (1,0,0) -> (0,1,0)",
          nearly(Matrix4::rotationZ(90).applyToPoint(Vector3(1, 0, 0)), Vector3(0, 1, 0)));
    check("Extra: rotationX(90): eixo (0,1,0) -> (0,0,1) (disco da cabeceira)",
          nearly(Matrix4::rotationX(90).applyToVector(Vector3(0, 1, 0)), Vector3(0, 0, 1)));
    check("Extra: rotationY(90): (0,0,1) -> (1,0,0)",
          nearly(Matrix4::rotationY(90).applyToPoint(Vector3(0, 0, 1)), Vector3(1, 0, 0)));
    // Ordem: T * S escala primeiro. (1,1,1) -> escala 2 -> (2,2,2) -> +1 em x -> (3,2,2).
    check("Extra: (T * S) aplica S primeiro",
          nearly((Matrix4::translation(1, 0, 0) * Matrix4::scale(2, 2, 2)).applyToPoint(Vector3(1, 1, 1)),
                 Vector3(3, 2, 2)));
}

static void testQuaternionAndAxis()
{
    check("rotationAroundAxis((0,0,0),(0,0,1),90) == rotationZ(90)",
          sameMatrix(Matrix4::rotationAroundAxis(Vector3(0, 0, 0), Vector3(0, 0, 1), 90),
                     Matrix4::rotationZ(90)));
    check("rotationAroundAxis((1,0,0),(0,0,1),180): (2,0,0) -> (0,0,0)",
          nearly(Matrix4::rotationAroundAxis(Vector3(1, 0, 0), Vector3(0, 0, 1), 180)
                     .applyToPoint(Vector3(2, 0, 0)), Vector3(0, 0, 0)));
    Quaternion q = Quaternion::fromAxisAngle(Vector3(0, 1, 0), 90);
    check("Quaternion fromAxisAngle((0,1,0),90).rotate(1,0,0) = (0,0,-1)",
          nearly(q.rotate(Vector3(1, 0, 0)), Vector3(0, 0, -1)));
    // q ⋄ (p,0) ⋄ q* e a matriz da eq. 27 têm de dar o mesmo resultado.
    Quaternion q2 = Quaternion::fromAxisAngle(Vector3(1, 0.4f, 0), 25);
    Vector3 p(0.3f, -1.2f, 2.5f);
    check("Extra: q ⋄ p ⋄ q* == toMatrix() * p (eixo obliquo, 25 graus)",
          nearly(q2.rotate(p), q2.toMatrix().applyToPoint(p)));
    check("Extra: eixo nao normalizado (0,0,5) gira igual a (0,0,1)",
          sameMatrix(Matrix4::rotationAroundAxis(Vector3(0, 0, 0), Vector3(0, 0, 5), 30),
                     Matrix4::rotationZ(30)));
}

static void testShearAndMirror()
{
    Matrix4 M = Matrix4::mirror(Vector3(2, 0, 0), Vector3(1, 0, 0));
    check("mirror((2,0,0),(1,0,0)): (3,1,1) -> (1,1,1) e det = -1",
          nearly(M.applyToPoint(Vector3(3, 1, 1)), Vector3(1, 1, 1)) && nearly(M.determinant3x3(), -1.f));
    check("mirror((2.8,0,6.2),(1,0,1)): (1.6,0,6.2) -> (2.8,0,7.4)",
          nearly(Matrix4::mirror(Vector3(2.8f, 0, 6.2f), Vector3(1, 0, 1)).applyToPoint(Vector3(1.6f, 0, 6.2f)),
                 Vector3(2.8f, 0, 7.4f)));
    check("shear(xy = 0.5): (0,2,0) -> (1,2,0)",
          nearly(Matrix4::shear(0.5f, 0, 0, 0, 0, 0).applyToPoint(Vector3(0, 2, 0)), Vector3(1, 2, 0)));

    float k = 0;
    bool uniform    = Matrix4::scale(2, 2, 2).isSimilarity(k) && nearly(k, 2.f);
    bool nonUniform = Matrix4::scale(1, 2, 1).isSimilarity(k);
    bool sheared    = Matrix4::shear(0.5f, 0, 0, 0, 0, 0).isSimilarity(k);
    check("Extra: isSimilarity: escala uniforme sim (k = 2); nao uniforme e cisalhamento nao",
          uniform && !nonUniform && !sheared);
}

static void testNormalMatrix()
{
    // Rotação pura: (R^-1)^T = R (a "nota prática" do texto do professor).
    check("Extra: normalMatrix de uma rotacao e a propria rotacao",
          sameMatrix(Matrix4::rotationZ(30).normalMatrix(), Matrix4::rotationZ(30)));
    // Translação não mexe em normais.
    check("Extra: normalMatrix de uma translacao e a identidade",
          sameMatrix(Matrix4::translation(1, 2, 3).normalMatrix(), Matrix4()));
    // Escala não uniforme: o plano x + y = c vira x + y/2 = c, normal (1, 0.5, 0).
    Vector3 n = Matrix4::scale(1, 2, 1).normalMatrix().applyToVector(Vector3(1, 1, 0).normalized()).normalized();
    check("Extra: escala (1,2,1) leva a normal (1,1,0) para a direcao (1,0.5,0)",
          nearly(n, Vector3(1, 0.5f, 0).normalized()));
    // Malha cisalhada: as normais levadas por (M^-1)^T são iguais às calculadas
    // de novo a partir dos vértices (regra da mão direita).
    Material m;
    std::shared_ptr<Mesh> box = Mesh::boxAt("caixa", m, Vector3(1, 1, 1), Vector3(1, 2, 1));
    box->transform(Matrix4::shear(-0.3f, 0, 0, 0.2f, 0, 0));
    Mesh fromVertices = *box;
    fromVertices.recomputeNormalsAndBounds();
    bool same = true;
    for (size_t i = 0; i < box->faces.size(); i++)
        if (!nearly(box->faces[i].normal, fromVertices.faces[i].normal)) same = false;
    check("Extra: malha cisalhada: normais por (M^-1)^T == normais pelos vertices", same);
    // A mesma conta aplicando M direto na normal (o jeito ERRADO) daria outra direção.
    Vector3 wrong = Matrix4::shear(0.5f, 0, 0, 0, 0, 0).applyToVector(Vector3(0, 1, 0)).normalized();
    Vector3 right = Matrix4::shear(0.5f, 0, 0, 0, 0, 0).normalMatrix().applyToVector(Vector3(0, 1, 0)).normalized();
    check("Extra: no cisalhamento, M n != (M^-1)^T n (por isso a matriz das normais)",
          !nearly(wrong, right) && nearly(right, Vector3(0, 1, 0)));
}

static void testObjectTransforms()
{
    Material m;
    // Espelho numa malha: com flipFaces as normais continuam para fora.
    std::shared_ptr<Mesh> box = Mesh::boxAt("caixa", m, Vector3(1, 1, 1), Vector3(1, 1, 1));
    box->transform(Matrix4::mirror(Vector3(0, 0, 0), Vector3(1, 0, 0)));   // x -> -x
    bool outward = true;
    Vector3 center(-1.5f, 1.5f, 1.5f);
    for (const Mesh::Face& f : box->faces) {
        int a, b, c;
        box->faceVertices(f, a, b, c);
        Vector3 centroid = (box->vertices[a] + box->vertices[b] + box->vertices[c]) / 3.f;
        if (f.normal.dot(centroid - center) <= 0.f) outward = false;
    }
    check("Extra: malha espelhada mantem as 12 normais para fora", outward);

    // Disco da cabeceira: base (0,0,0), eixo y -> rotationX(90) -> translation(5,1.8,0.2).
    Cylinder disk("disco", Vector3(0, 0, 0), Vector3(0, 1, 0), 0.2f, 1.8f, m);
    disk.transform(Matrix4::rotationX(90));
    disk.transform(Matrix4::translation(5, 1.8f, 0.2f));
    check("Extra: cilindro rotacionado e transladado: base (5,1.8,0.2), eixo (0,0,1)",
          nearly(disk.baseCenter, Vector3(5, 1.8f, 0.2f)) && nearly(disk.axis, Vector3(0, 0, 1))
              && nearly(disk.height, 0.2f) && nearly(disk.radius, 1.8f));

    // Cisalhamento numa esfera: não suportado, a esfera não muda.
    Sphere s("esfera", Vector3(1, 1, 1), 0.5f, m);
    s.transform(Matrix4::shear(0.5f, 0, 0, 0, 0, 0));
    check("Extra: cisalhamento recusado na esfera (centro e raio iguais)",
          nearly(s.center, Vector3(1, 1, 1)) && nearly(s.radius, 0.5f));
}

static void testLights()
{
    SpotLight spot("spot", Vector3(0, 5, 0), Vector3(0, -1, 0), 30.f, 2.f, Color(1, 1, 1));
    Color full = spot.intensityAt(Vector3(0, 0, 0)), off = spot.intensityAt(Vector3(5, 0, 0));
    check("Spot cutoff 30: cheio em (0,0,0) e zero em (5,0,0)",
          nearly(full.r, 1.f) && nearly(off.r, 0.f) && nearly(off.g, 0.f));

    DirectionalLight sun("sol", Vector3(1, -0.8f, -0.3f), Color(1, 1, 1));
    check("Direcional: distancia infinita e directionToLight = -direction",
          std::isinf(sun.distanceToLight(Vector3(1, 1, 1)))
              && nearly(sun.directionToLight(Vector3(1, 1, 1)), -Vector3(1, -0.8f, -0.3f).normalized()));

    // Sombra: esfera entre a luz pontual e o ponto do piso.
    Scene scene;
    Material m;
    scene.objects.push_back(std::make_shared<Sphere>("bloqueio", Vector3(0, 2, 0), 0.5f, m));
    PointLight lamp("lampada", Vector3(0, 4, 0), Color(1, 1, 1));
    PhongShader shader;
    check("Extra: ponto (0,0,0) na sombra da esfera; ponto (3,0,0) iluminado",
          shader.isInShadow(scene, Vector3(0, 0, 0), Vector3(0, 1, 0), lamp)
              && !shader.isInShadow(scene, Vector3(3, 0, 0), Vector3(0, 1, 0), lamp));
}

static void testOctant()
{
    Scene outside;
    outside.objects.push_back(std::make_shared<Sphere>("esfera_negativa", Vector3(-1, 1, 1), 0.5f, Material()));
    check("checkFirstOctant: esfera em (-1,1,1) -> false", !checkFirstOctant(outside));

    // A cena das Pessoas 1 e 2 inteira (sem câmera) tem de ficar no 1º octante.
    Scene bedroom;
    Palette palette = makePalette(bedroom, findAssetsDir(ASSETS_DIR));
    SceneBuilder::addRoomShell(bedroom, palette);
    SceneBuilder::addFurniture(bedroom, palette);
    SceneBuilder::addTransformedPieces(bedroom, palette);
    SceneBuilder::addLights(bedroom);
    check("Extra: quarto inteiro no 1o octante e com 4 luzes (3 + ambiente)",
          checkFirstOctant(bedroom) && bedroom.lights.size() == 3);
}

int main()
{
    testBasicMatrices();
    testQuaternionAndAxis();
    testShearAndMirror();
    testNormalMatrix();
    testObjectTransforms();
    testLights();
    testOctant();
    std::cout << (failures == 0 ? "\nTodos os testes PASSARAM.\n" : "\nHa testes que FALHARAM.\n");
    return failures == 0 ? 0 : 1;
}
