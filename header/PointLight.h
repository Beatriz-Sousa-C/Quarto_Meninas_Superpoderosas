// ===== header/PointLight.h  (dono: Pessoa 2)
#pragma once
#include "Light.h"

class PointLight : public Light {
public:
    Vector3 position;
    PointLight(const std::string& name, const Vector3& position, const Color& intensity);
    Vector3 directionToLight(const Vector3& P) const override;
    float   distanceToLight (const Vector3& P) const override;
    Color   intensityAt     (const Vector3& P) const override;
};
