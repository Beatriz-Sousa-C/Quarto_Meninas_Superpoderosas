// ===== header/Texture.h  (dono: Pessoa 1)
#pragma once
#include <string>
#include <vector>
#include "Color.h"

// Imagem carregada com stb_image. (u, v) em [0,1] com repetição (tiling).
class Texture {
    int width_ = 0, height_ = 0;
    std::vector<unsigned char> pixels_;         // RGB, 3 bytes por pixel
public:
    float tilesU = 1.f, tilesV = 1.f;           // quantas vezes a imagem se repete
    bool  loadFromFile(const std::string& path);
    Color sample(float u, float v) const;       // vizinho mais próximo; cor em [0,1]
};
