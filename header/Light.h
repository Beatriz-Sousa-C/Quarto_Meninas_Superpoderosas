// ===== header/Light.h  (dono: Pessoa 2)
#pragma once
#include <string>
#include "Vector3.h"
#include "Color.h"

class Light {
public:
    std::string name;
    Color       intensity;
    bool        enabled = true;                 // liga/desliga na interface
    Light(const std::string& name, const Color& intensity);
    virtual ~Light() = default;
    virtual Vector3 directionToLight(const Vector3& P) const = 0; // L unitário, de P para a luz
    virtual float   distanceToLight (const Vector3& P) const = 0; // +infinito na direcional
    virtual Color   intensityAt     (const Vector3& P) const = 0; // spot atenua fora do cone
};
