// Material.cpp  (dono: Thayná)
//
// Um material guarda os coeficientes do modelo de Phong:
//   ka = reflexão ambiente, kd = reflexão difusa, ks = reflexão especular,
//   m  = shininess (expoente do brilho especular).
// Convenção da equipe: ka = kd em todos os materiais (a luz ambiente
// aparece na mesma cor do objeto) e ks baixo (quase sem brilho).
// Se "texture" não for nulo, a cor da textura substitui ka e kd
// (quem faz essa troca é o PhongShader::diffuseAt, da Bia).
#include "Material.h"

// Material padrão: cinza fosco. Só é usado se alguém esquecer de definir o material.
Material::Material()
    : name("padrao"),
      ka(0.7f, 0.7f, 0.7f),
      kd(0.7f, 0.7f, 0.7f),
      ks(0.05f, 0.05f, 0.05f),
      shininess(8.f),
      texture(nullptr)
{
}

Material::Material(const std::string& name, const Color& ka, const Color& kd,
                   const Color& ks, float shininess, const Texture* texture)
    : name(name), ka(ka), kd(kd), ks(ks), shininess(shininess), texture(texture)
{
}
