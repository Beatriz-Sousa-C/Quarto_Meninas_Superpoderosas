// Light.cpp  (dono: Pessoa 2)
// Classe base das fontes de luz (capítulo 6, seção 6.2). Cada tipo de luz
// responde três perguntas para um ponto P da cena:
//   directionToLight(P): l, vetor unitário de P para a luz;
//   distanceToLight(P):  até onde o raio de sombra precisa ir;
//   intensityAt(P):      I_F que chega em P (o spot apaga fora do cone).
// A luz ambiente não é uma classe: é a cor scene.ambientLight (I_A).
#include "Light.h"

Light::Light(const std::string& name, const Color& intensity)
    : name(name), intensity(intensity)
{
}
