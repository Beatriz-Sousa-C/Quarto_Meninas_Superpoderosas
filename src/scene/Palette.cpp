// Palette.cpp  (dono: Pessoa 1) — materiais da tabela 4.2 do plano.
//
// Direção de arte: cores pastéis, pouco brilho (ks baixo) e ka = kd.
// São 14 materiais (o barema pede pelo menos 4) e 1 textura (piso).
#include "Palette.h"
#include <iostream>
#include <memory>

// Cria um material com ka = kd (convenção da equipe) e ks cinza.
//   kd        = cor difusa (R, G, B) em [0,1]
//   ks        = intensidade do brilho especular (mesmo valor em R, G e B)
//   shininess = expoente m do termo especular (R·V)^m
static Material makeMaterial(const std::string& name, const Color& kd,
                             float ks, float shininess)
{
    return Material(name, kd, kd, Color(ks, ks, ks), shininess);
}

// Carrega a textura do piso e a coloca em scene.textures (a cena é a dona).
// Devolve o ponteiro para o material usar, ou nullptr se a imagem não abrir.
static const Texture* loadFloorTexture(Scene& scene, const std::string& assetsDir)
{
    std::shared_ptr<Texture> wood = std::make_shared<Texture>();
    if (!wood->loadFromFile(assetsDir + "/piso_madeira.png")) {
        std::cerr << "Aviso: piso sem textura (usando a cor kd do material).\n";
        return nullptr;
    }
    wood->tilesU = 4.f;     // a imagem se repete 4 x 4 vezes no piso de 10 x 10
    wood->tilesV = 4.f;
    scene.textures.push_back(wood);
    return wood.get();
}

Palette makePalette(Scene& scene, const std::string& assetsDir)
{
    Palette p;
    // --- estrutura do quarto ---
    p.wall    = makeMaterial("parede_salmao",   Color(0.98f, 0.80f, 0.78f), 0.05f, 8.f);
    p.ceiling = makeMaterial("teto",            Color(0.98f, 0.93f, 0.92f), 0.03f, 4.f);
    p.frame   = makeMaterial("moldura_branca",  Color(0.95f, 0.95f, 0.95f), 0.10f, 16.f);
    // Piso: kd é a cor média da madeira, usada só se a textura não carregar.
    p.floor   = makeMaterial("piso_madeira",    Color(0.88f, 0.75f, 0.60f), 0.08f, 16.f);
    p.floor.texture = loadFloorTexture(scene, assetsDir);

    // --- colcha: uma faixa por menina ---
    p.sheetGreen = makeMaterial("colcha_verde_docinho",  Color(0.45f, 0.80f, 0.45f), 0.05f, 8.f);
    p.sheetPink  = makeMaterial("colcha_rosa_florzinha", Color(0.96f, 0.55f, 0.75f), 0.05f, 8.f);
    p.sheetBlue  = makeMaterial("colcha_azul_lindinha",  Color(0.50f, 0.75f, 0.96f), 0.05f, 8.f);

    // --- móveis ---
    p.pillow    = makeMaterial("travesseiro_branco", Color(0.97f, 0.97f, 0.97f), 0.05f, 8.f);
    p.bedFrame  = makeMaterial("cama_rosa_escuro",   Color(0.92f, 0.45f, 0.66f), 0.10f, 16.f);
    p.furniture = makeMaterial("movel_rosa_claro",   Color(0.96f, 0.68f, 0.82f), 0.10f, 16.f);
    p.rug       = makeMaterial("tapete_rosa_bebe",   Color(0.99f, 0.88f, 0.94f), 0.02f, 4.f);

    // --- abajur e detalhes ---
    p.lampShade = makeMaterial("cupula_creme",   Color(0.99f, 0.96f, 0.90f), 0.05f, 8.f);
    p.metal     = makeMaterial("metal",          Color(0.70f, 0.70f, 0.75f), 0.40f, 32.f);
    p.knob      = makeMaterial("puxador_dourado", Color(0.85f, 0.75f, 0.40f), 0.30f, 32.f);
    return p;
}
