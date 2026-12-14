// CameraPresets.cpp  (Lara) — câmeras prontas (tabela 4.4 do plano).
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

// Ortográfica: janela -2.9 a 2.9 em unidades do MUNDO. Na ortográfica cada raio
// NASCE no seu ponto da janela, então a janela inteira precisa estar dentro do quarto.
// Com o olho em y = 2.9, a janela vai de y = 0 (piso) a y = 5.8 (face de baixo do teto).
// (Com y = 3 ela ia até 5.9 e a linha de cima nascia dentro da laje do teto.)
// O plano dizia ±3.2, mas aí apareciam faixas de céu abaixo do piso e acima do teto.
void CameraPresets::orthographic(Camera& camera)
{
    place(camera, Vector3(5, 2.9f, 9.5f), Vector3(5, 2.9f, 0), Vector3(5, 3.9f, 9.5f), 1.f, 2.9f,
          Projection::Orthographic);
}

// Oblíqua cabinet: raios paralelos e inclinados (φ = 45°, L = 0.5).
// Como na ortográfica, cada raio nasce no seu ponto da janela, então a janela
// precisa caber DENTRO do quarto: altura de no máximo 5.8 (do piso ao teto).
// Com o olho em y = 2.9 e meia-largura 2.9, a janela vai de y = 0 a y = 5.8.
// (A versão anterior, centro (1.0, 0.3) e meia-largura 3.6, ia de y = -0.3 a 6.9:
// os raios de baixo nasciam sob o piso e mostravam o céu, e os de cima nasciam
// acima do teto e mostravam a face de FORA dele.)
// Na oblíqua o fundo aparece deslocado para cima e para a direita
// (L · profundidade · (cos φ, sen φ)). Para caberem o coração da cabeceira, a cama,
// a mesa, uma cadeira e o tapete numa janela de 5.8 x 5.8, o olho vem para z = 8.3
// (menos profundidade, menos deslocamento; as cadeiras vão só até z = 7.8) e a
// janela é deslocada 0.8 para a direita: x do mundo de 2.9 a 8.7.
void CameraPresets::oblique(Camera& camera)
{
    place(camera, Vector3(5, 2.9f, 8.3f), Vector3(5, 2.9f, 0), Vector3(5, 3.9f, 8.3f), 1.f, 2.9f,
          Projection::Oblique);
    camera.obliqueAngleDegrees = 45.f;
    camera.obliqueFactor       = 0.5f;
    camera.xmin = 0.8f - 2.9f;  camera.xmax = 0.8f + 2.9f;
}

void SceneBuilder::setDefaultCamera(Scene& scene)
{
    CameraPresets::onePoint(scene.camera);
}
