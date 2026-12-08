// ===== header/Palette.h  (dono: Pessoa 1)
#pragma once
#include <string>
#include "Scene.h"

struct Palette {
    Material wall, floor, ceiling, frame;           // estrutura
    Material sheetGreen, sheetPink, sheetBlue;      // colcha: Docinho, Florzinha, Lindinha
    Material pillow, bedFrame, furniture, rug;      // móveis
    Material lampShade, metal, knob;                // abajur e detalhes
};
// Cria os materiais e carrega a(s) textura(s) em scene.textures.
Palette makePalette(Scene& scene, const std::string& assetsDir);
