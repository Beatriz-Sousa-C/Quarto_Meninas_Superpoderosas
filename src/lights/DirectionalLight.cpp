// DirectionalLight.cpp  (dono: Pessoa 2)
// Fonte distante (capítulo 6, 6.2.5), como o sol: só importam a direção e a
// intensidade. Todos os raios chegam paralelos.
// "direction" é o sentido em que a luz VIAJA (do sol para a cena).
#include "DirectionalLight.h"
#include <limits>

DirectionalLight::DirectionalLight(const std::string& name, const Vector3& direction,
                                   const Color& intensity)
    : Light(name, intensity), direction(direction.normalized())
{
}

// O vetor l aponta de P PARA a luz: o contrário do sentido em que ela viaja.
Vector3 DirectionalLight::directionToLight(const Vector3&) const
{
    return -direction;
}

// A luz está "no infinito": o raio de sombra testa qualquer distância.
float DirectionalLight::distanceToLight(const Vector3&) const
{
    return std::numeric_limits<float>::infinity();
}

Color DirectionalLight::intensityAt(const Vector3&) const
{
    return intensity;
}
