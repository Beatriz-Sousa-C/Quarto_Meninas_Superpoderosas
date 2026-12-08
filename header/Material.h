// ===== header/Material.h  (dono: Pessoa 1)
#pragma once
#include <string>
#include "Color.h"

class Texture;

class Material {
public:
    std::string    name;
    Color          ka, kd, ks;
    float          shininess = 8.f;
    const Texture* texture   = nullptr;         // se != nullptr, a textura substitui ka e kd
    Material();
    Material(const std::string& name, const Color& ka, const Color& kd,
             const Color& ks, float shininess, const Texture* texture = nullptr);
};
