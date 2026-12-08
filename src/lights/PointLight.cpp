// PointLight.cpp  (dono: Pessoa 2)
// Fonte pontual (capítulo 6, 6.2.3): emite igualmente em todas as direções,
// tem posição P_F e intensidade I_F. Gera sombras duras.
// (O capítulo cita a atenuação opcional 1/(a + b d + c d^2); o plano não usa.)
#include "PointLight.h"

PointLight::PointLight(const std::string& name, const Vector3& position, const Color& intensity)
    : Light(name, intensity), position(position)
{
}

// l = (P_F - P) / ||P_F - P||  (aula 3)
Vector3 PointLight::directionToLight(const Vector3& P) const
{
    return (position - P).normalized();
}

float PointLight::distanceToLight(const Vector3& P) const
{
    return (position - P).length();
}

Color PointLight::intensityAt(const Vector3&) const
{
    return intensity;
}
