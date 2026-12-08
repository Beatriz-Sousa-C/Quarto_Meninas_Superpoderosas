// ===== header/DirectionalLight.h  (dono: Pessoa 2)
#pragma once
#include "Light.h"

class DirectionalLight : public Light {
public:
    Vector3 direction;                          // sentido em que a luz VIAJA (do sol para a cena)
    DirectionalLight(const std::string& name, const Vector3& direction, const Color& intensity);
    Vector3 directionToLight(const Vector3& P) const override;   // = -direction
    float   distanceToLight (const Vector3& P) const override;   // infinito
    Color   intensityAt     (const Vector3& P) const override;   // constante
};
