// ===== header/SceneBuilder.h  (dono: Pessoa 3 — integração)
#pragma once
#include <string>
#include "Scene.h"
#include "Palette.h"

namespace SceneBuilder {
    Scene buildBedroom(const std::string& assetsDir);       // chama as funções abaixo, em ordem
    void  addFurniture        (Scene&, const Palette&);     // Pessoa 1: src/scene/SceneFurniture.cpp
    void  addRoomShell        (Scene&, const Palette&);     // Pessoa 2: src/scene/SceneRoom.cpp
    void  addTransformedPieces(Scene&, const Palette&);     // Pessoa 2: src/scene/SceneTransformed.cpp
    void  addLights           (Scene&);                     // Pessoa 2: src/scene/SceneLights.cpp
    void  setDefaultCamera    (Scene&);                     // Pessoa 3: src/scene/CameraPresets.cpp
}
