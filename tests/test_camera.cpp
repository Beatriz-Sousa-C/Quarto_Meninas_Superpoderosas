// test_camera.cpp  (dono: Pessoa 3)
// Testes de aceitação da câmera, das projeções, do zoom, do pick e do render.
// Cada teste imprime PASSOU ou FALHOU.
#include <cmath>
#include <iostream>
#include <string>
#include "Camera.h"
#include "Renderer.h"
#include "SceneBuilder.h"
#include "CameraPresets.h"
#include "Framebuffer.h"

#include "AssetsDir.h"

#ifndef ASSETS_DIR
#define ASSETS_DIR "assets"
#endif

static int failures = 0;

static bool nearly(float a, float b) { return std::fabs(a - b) < 1e-4f; }
static bool nearly(const Vector3& a, const Vector3& b)
{
    return nearly(a.x, b.x) && nearly(a.y, b.y) && nearly(a.z, b.z);
}

static void check(const std::string& name, bool ok)
{
    std::cout << (ok ? "PASSOU  " : "FALHOU  ") << name << "\n";
    if (!ok) failures++;
}

// Câmera dos testes do plano: Eye (5,5,10), At (5,5,0), Up (5,6,10).
static Camera testCamera()
{
    Camera camera;
    camera.eye = Vector3(5, 5, 10);
    camera.at  = Vector3(5, 5, 0);
    camera.up  = Vector3(5, 6, 10);
    camera.updateBasis();
    return camera;
}

static void testBasisAndMatrices()
{
    Camera camera = testCamera();
    check("Base: kc = (0,0,1), ic = (1,0,0), jc = (0,1,0)",
          nearly(camera.kc, Vector3(0, 0, 1)) && nearly(camera.ic, Vector3(1, 0, 0))
              && nearly(camera.jc, Vector3(0, 1, 0)));

    // M_w->c · M_c->w = identidade (uma é a inversa da outra).
    Camera tilted;
    CameraPresets::threePoint(tilted);
    Matrix4 product = tilted.worldToCamera() * tilted.cameraToWorld();
    bool identity = true;
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            if (!nearly(product.m[i][j], (i == j) ? 1.f : 0.f)) identity = false;
    check("Extra: M_w->c * M_c->w = identidade (camera de 3 pontos de fuga)", identity);
    check("Extra: M_w->c leva o olho E para a origem (0,0,0)",
          nearly(tilted.worldToCamera().applyToPoint(tilted.eye), Vector3(0, 0, 0)));
}

static void testRays()
{
    Camera camera = testCamera();                 // janela -1 a 1, d = 1, perspectiva
    Ray ray = camera.rayForPixel(0, 0, 1, 1);
    check("Imagem 1x1, perspectiva: o raio do pixel (0,0) tem dr = (0,0,-1)",
          nearly(ray.direction, Vector3(0, 0, -1)) && nearly(ray.origin, Vector3(5, 5, 10)));

    camera.projection = Projection::Orthographic;
    Ray a = camera.rayForPixel(0, 0, 4, 4), b = camera.rayForPixel(3, 2, 4, 4);
    check("Ortografica: todos os raios tem dr = -kc e origens diferentes",
          nearly(a.direction, -camera.kc) && nearly(b.direction, -camera.kc)
              && !nearly(a.origin, b.origin));

    camera.projection = Projection::Oblique;
    camera.obliqueFactor = 1.f;                   // cavaleira
    Ray o = camera.rayForPixel(0, 0, 4, 4);
    float angleWithNormal = std::acos(o.direction.dot(-camera.kc)) * 180.f / 3.14159265f;
    check("Extra: obliqua cavaleira (L = 1): raio a 45 graus da normal da janela",
          std::fabs(angleWithNormal - 45.f) < 1e-2f);

    // Na perspectiva, só importa (tamanho da janela) / d: d = 2 com janela ±0.6
    // dá os mesmos raios que d = 1 com janela ±0.3.
    Camera big = testCamera(), small = testCamera();
    big.d = 2.f;  big.xmin = big.ymin = -0.6f;  big.xmax = big.ymax = 0.6f;
    small.xmin = small.ymin = -0.3f;  small.xmax = small.ymax = 0.3f;
    check("Extra: zoom por d == zoom pela janela (mesmos raios)",
          nearly(big.rayForPixel(7, 3, 10, 10).direction, small.rayForPixel(7, 3, 10, 10).direction));
}

static void testZoom()
{
    Camera camera = testCamera();
    camera.zoom(0.5f);
    check("zoom(0.5) com janela -1 a 1 -> janela -0.5 a 0.5",
          nearly(camera.xmin, -0.5f) && nearly(camera.xmax, 0.5f)
              && nearly(camera.ymin, -0.5f) && nearly(camera.ymax, 0.5f));
}

// Acha o pixel onde um ponto do mundo aparece (câmera em perspectiva), usando a
// M_w->c da aula 12 e a semelhança de triângulos: x_janela = -d x_c / z_c.
static void pixelOf(const Camera& camera, const Vector3& P, int size, int& col, int& row)
{
    Vector3 Pc = camera.worldToCamera().applyToPoint(P);
    float xw = -camera.d * Pc.x / Pc.z, yw = -camera.d * Pc.y / Pc.z;
    col = static_cast<int>((xw - camera.xmin) / (camera.xmax - camera.xmin) * size);
    row = static_cast<int>((camera.ymax - yw) / (camera.ymax - camera.ymin) * size);
}

static void testPickAndRender()
{
    Scene scene = SceneBuilder::buildBedroom(findAssetsDir(ASSETS_DIR));
    Renderer renderer;
    int col, row;
    pixelOf(scene.camera, Vector3(7.8f, 0.95f, 1.37f), 500, col, row);   // centro do puxador
    HitRecord hit;
    int index = renderer.pick(scene, col, row, 500, 500, hit);
    check("Pick no puxador do criado-mudo -> \"criado_mudo_puxador\"",
          index >= 0 && scene.objects[index]->name == "criado_mudo_puxador");

    Framebuffer fb(500, 500);
    renderer.render(scene, fb);                   // imprime o tempo no console
    const std::uint8_t* center = fb.data() + (250 * 500 + 250) * 3;
    bool notSky = !(center[0] == static_cast<std::uint8_t>(255 * scene.background.r)
                    && center[2] == static_cast<std::uint8_t>(255 * scene.background.b));
    check("Render 500x500 do quarto (tempo impresso acima) e centro nao e o ceu", notSky);
}

int main()
{
    testBasisAndMatrices();
    testRays();
    testZoom();
    testPickAndRender();
    std::cout << (failures == 0 ? "\nTodos os testes PASSARAM.\n" : "\nHa testes que FALHARAM.\n");
    return failures == 0 ? 0 : 1;
}
