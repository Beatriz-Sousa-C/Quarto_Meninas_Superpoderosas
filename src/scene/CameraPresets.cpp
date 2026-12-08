// CameraPresets.cpp  (dono: Pessoa 3) — câmeras prontas (tabela 4.4 do plano).
//
// Por que cada uma dá 1, 2 ou 3 pontos de fuga (capítulo 5, 5.1.5):
// arestas PARALELAS ao plano da janela continuam paralelas na imagem; as que
// não são paralelas convergem para um ponto de fuga. O quarto tem arestas em
// 3 direções (x, y, z):
//   1 ponto:  visada paralela a z -> só as arestas em z convergem;
//   2 pontos: visada horizontal e girada -> x e z convergem, as verticais não;
//   3 pontos: visada inclinada para baixo e girada -> x, y e z convergem.
#include "CameraPresets.h"
#include "SceneBuilder.h"

// Ajusta olho, alvo, Up point, d e janela quadrada [-half, half] e recalcula a base.
static void place(Camera& camera, const Vector3& eye, const Vector3& at, const Vector3& up,
                  float d, float half, Projection projection)
{
    camera.eye = eye;
    camera.at  = at;
    camera.up  = up;
    camera.d   = d;
    camera.xmin = -half;  camera.xmax = half;
    camera.ymin = -half;  camera.ymax = half;
    camera.projection = projection;
    camera.updateBasis();
}

// Padrão: da porta, olhando para o fundo (-z). Up = olho + (0, 1, 0).
void CameraPresets::onePoint(Camera& camera)
{
    place(camera, Vector3(5, 3, 9.5f), Vector3(5, 3, 0), Vector3(5, 4, 9.5f), 1.f, 0.6f,
          Projection::Perspective);
}

void CameraPresets::twoPoint(Camera& camera)
{
    place(camera, Vector3(9.2f, 3, 9.3f), Vector3(3.5f, 3, 2.5f), Vector3(9.2f, 4, 9.3f), 1.f, 0.6f,
          Projection::Perspective);
}

void CameraPresets::threePoint(Camera& camera)
{
    place(camera, Vector3(9.2f, 5.3f, 9.3f), Vector3(3.5f, 0.5f, 2.5f), Vector3(9.2f, 6.3f, 9.3f),
          1.f, 0.6f, Projection::Perspective);
}

// Ortográfica: mesma posição da padrão, janela -2.9 a 2.9 em unidades do MUNDO
// (os raios são paralelos; o olho está em y = 3, então a janela mostra y de 0.1 a 5.9:
// do piso ao teto, que vai até 5.8). O plano dizia ±3.2, mas aí apareciam faixas de
// céu abaixo do piso e acima do teto.
void CameraPresets::orthographic(Camera& camera)
{
    place(camera, Vector3(5, 3, 9.5f), Vector3(5, 3, 0), Vector3(5, 4, 9.5f), 1.f, 2.9f,
          Projection::Orthographic);
}

// Oblíqua cabinet: mesma posição da padrão, raios inclinados (φ = 45°, L = 0.5).
// Na oblíqua o fundo do quarto aparece deslocado para cima e para a direita
// (L · profundidade · (cos φ, sen φ)), então a janela é deslocada para o mesmo
// lado e um pouco maior: centro (1.0, 0.3), meia-largura 3.6. Assim cabem a
// cama, a mesa e o tapete.
void CameraPresets::oblique(Camera& camera)
{
    orthographic(camera);
    camera.projection          = Projection::Oblique;
    camera.obliqueAngleDegrees = 45.f;
    camera.obliqueFactor       = 0.5f;
    camera.xmin = 1.0f - 3.6f;  camera.xmax = 1.0f + 3.6f;
    camera.ymin = 0.3f - 3.6f;  camera.ymax = 0.3f + 3.6f;
}

void SceneBuilder::setDefaultCamera(Scene& scene)
{
    CameraPresets::onePoint(scene.camera);
}
