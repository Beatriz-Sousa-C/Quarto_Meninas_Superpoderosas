// ===== header/HitRecord.h  (compartilhado)
#pragma once
#include "Vector3.h"
#include "Material.h"

class Object;

class HitRecord {
public:
    float           t = 0.f;
    Vector3         point, normal;              // normal unitária, apontando para FORA da superfície
    const Material* material = nullptr;
    const Object*   object   = nullptr;
    float           u = 0.f, v = 0.f;           // coordenadas de textura (só quem tem textura preenche)
};
