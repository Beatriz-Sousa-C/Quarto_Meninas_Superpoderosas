// ===== header/Scene.h  (compartilhado)
#pragma once
#include <memory>
#include <vector>
#include "Camera.h"
#include "Object.h"
#include "Light.h"
#include "Texture.h"

class Scene {
public:
    Camera camera;
    Color  ambientLight{0.25f, 0.22f, 0.24f};
    Color  background  {0.55f, 0.78f, 0.95f};   // azul-céu: é o que se vê pela janela
    std::vector<std::shared_ptr<Object>>  objects;
    std::vector<std::shared_ptr<Light>>   lights;
    std::vector<std::shared_ptr<Texture>> textures;  // a cena é dona das texturas
};
