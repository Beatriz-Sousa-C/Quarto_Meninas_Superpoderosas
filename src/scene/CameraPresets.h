// CameraPresets.h  (dono: Pessoa 3) — câmeras prontas (tabela 4.4 do plano).
#pragma once
#include "Camera.h"

namespace CameraPresets {
    void onePoint    (Camera& camera);   // perspectiva, 1 ponto de fuga (câmera padrão)
    void twoPoint    (Camera& camera);   // perspectiva, 2 pontos de fuga
    void threePoint  (Camera& camera);   // perspectiva, 3 pontos de fuga
    void orthographic(Camera& camera);   // ortográfica (janela em unidades do mundo)
    void oblique     (Camera& camera);   // oblíqua cabinet (φ = 45°, L = 0.5)
}
