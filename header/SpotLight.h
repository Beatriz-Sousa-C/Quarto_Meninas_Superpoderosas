// ===== header/SpotLight.h  (dono: Pessoa 2)
#pragma once
#include "Light.h"

class SpotLight : public Light {
public:
    Vector3 position, direction;                // direction: para onde o spot aponta (unitário)
    float   cutoffDegrees;                      // meio-ângulo do cone de luz
    float   exponent;                           // decaimento: (cos α)^exponent dentro do cone
    SpotLight(const std::string& name, const Vector3& position, const Vector3& direction,
              float cutoffDegrees, float exponent, const Color& intensity);
    Vector3 directionToLight(const Vector3& P) const override;
    float   distanceToLight (const Vector3& P) const override;
    Color   intensityAt     (const Vector3& P) const override;
};
