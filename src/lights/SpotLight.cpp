// SpotLight.cpp  (dono: Pessoa 2)
// Spot não uniforme (capítulo 6, 6.2.4): a intensidade se concentra na direção
// s do spot e decai com o ângulo φ entre s e o raio que sai da luz:
//   I = I_F (cos φ)^e = I_F (l·s)^e      (l aqui é o vetor da LUZ para o ponto)
// Fora do cone (φ maior que o ângulo de corte) a intensidade é zero.
#include "SpotLight.h"
#include <cmath>

SpotLight::SpotLight(const std::string& name, const Vector3& position, const Vector3& direction,
                     float cutoffDegrees, float exponent, const Color& intensity)
    : Light(name, intensity), position(position), direction(direction.normalized()),
      cutoffDegrees(cutoffDegrees), exponent(exponent)
{
}

Vector3 SpotLight::directionToLight(const Vector3& P) const
{
    return (position - P).normalized();
}

float SpotLight::distanceToLight(const Vector3& P) const
{
    return (position - P).length();
}

// L vai de P para a luz; -L vai da luz para P. cos φ = (-L)·s.
Color SpotLight::intensityAt(const Vector3& P) const
{
    const float PI  = 3.14159265358979f;
    float cosPhi    = (-directionToLight(P)).dot(direction);
    float cosCutoff = std::cos(cutoffDegrees * PI / 180.f);
    if (cosPhi < cosCutoff) return Color(0.f, 0.f, 0.f);   // fora do cone de luz
    return intensity * std::pow(cosPhi, exponent);          // decai com (cos φ)^e
}
