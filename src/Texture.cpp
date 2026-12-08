// Texture.cpp  (dono: Pessoa 1)
//
// Textura = imagem m x m (aula 11). Para um ponto PI de uma superfície,
// calculamos frações (fx, fy) entre 0 e 1 (no nosso Quad, são u e v) e
// pegamos o pixel correspondente:
//     coluna c = fx * largura
//     linha  l = (1 - fy) * altura     (a linha 0 da imagem é o TOPO)
//     kd = (r, g, b) / 255
#define STB_IMAGE_IMPLEMENTATION          // só neste .cpp: gera o código do stb_image
#include "../third_party/stb_image.h"
#include "Texture.h"
#include <cmath>
#include <iostream>

bool Texture::loadFromFile(const std::string& path)
{
    int channelsInFile = 0;
    // O último argumento (3) força RGB: 3 bytes por pixel, mesmo se o PNG tiver alfa.
    unsigned char* data = stbi_load(path.c_str(), &width_, &height_, &channelsInFile, 3);
    if (data == nullptr) {
        std::cerr << "Textura nao carregada: " << path << " (" << stbi_failure_reason() << ")\n";
        width_ = height_ = 0;
        return false;
    }
    pixels_.assign(data, data + width_ * height_ * 3);   // copia para o vector (a classe é dona)
    stbi_image_free(data);
    return true;
}

// Amostragem por vizinho mais próximo, com repetição (tiling).
// u e v chegam em [0,1]; tilesU = 4 faz a imagem caber 4 vezes ao longo de u.
Color Texture::sample(float u, float v) const
{
    if (pixels_.empty()) return Color(1.f, 0.f, 1.f);   // magenta: textura faltando, fácil de ver

    // Repetição: ficamos só com a parte fracionária de u*tilesU (ex.: 2.3 -> 0.3).
    float fx = u * tilesU - std::floor(u * tilesU);
    float fy = v * tilesV - std::floor(v * tilesV);

    int col = static_cast<int>(fx * width_);             // c = fx * largura
    int row = static_cast<int>((1.f - fy) * height_);    // l = (1 - fy) * altura (v invertido)
    if (col > width_  - 1) col = width_  - 1;            // fx = 1 cairia fora da imagem
    if (row > height_ - 1) row = height_ - 1;

    int index = (row * width_ + col) * 3;                // 3 bytes (R, G, B) por pixel
    return Color(pixels_[index + 0] / 255.f,
                 pixels_[index + 1] / 255.f,
                 pixels_[index + 2] / 255.f);
}
