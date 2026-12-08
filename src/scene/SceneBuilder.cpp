// SceneBuilder.cpp  (dono: Pessoa 3 — integração)
// Monta o quarto chamando a parte de cada pessoa, nesta ordem.
#include "SceneBuilder.h"
#include "OctantCheck.h"
#include <iostream>

Scene SceneBuilder::buildBedroom(const std::string& assetsDir)
{
    Scene scene;
    Palette palette = makePalette(scene, assetsDir);   // Pessoa 1: materiais e textura
    addRoomShell(scene, palette);                      // Pessoa 2: paredes, teto, janela, porta
    addFurniture(scene, palette);                      // Pessoa 1: piso, cama, criado-mudo, mesa...
    addTransformedPieces(scene, palette);              // Pessoa 2: travesseiros, cadeiras, pés...
    addLights(scene);                                  // Pessoa 2: ambiente, teto, abajur, sol
    setDefaultCamera(scene);                           // Pessoa 3: câmera de 1 ponto de fuga
    if (!checkFirstOctant(scene)) {
        std::cout << "AVISO: ha objetos fora do 1o octante (lista acima).\n";
    }
    return scene;
}
