// SceneRoom.cpp  (dono: Pessoa 2) — casca do quarto (tabela 4.1 do plano).
// Paredes com 0.2 de espessura PARA DENTRO do quarto (x, y, z de 0 a 10/6/10),
// para nada ficar negativo. Todas são caixas: boxAt = cubo unitário escalado e
// transladado (demonstra a escala e a translação).
#include "SceneBuilder.h"
#include "Layout.h"
#include "Mesh.h"

using Layout::ROOM_X;  using Layout::ROOM_Y;  using Layout::ROOM_Z;  using Layout::WALL;

static const float FRAME_DEPTH = 0.08f;   // moldura: x de 0.2 a 0.28 (sai da parede)
static const float FRAME_WIDTH = 0.1f;    // largura de cada ripa da moldura

static void addBox(Scene& scene, const std::string& name, const Material& m,
                   const Vector3& minCorner, const Vector3& size)
{
    scene.objects.push_back(Mesh::boxAt(name, m, minCorner, size));
}

// Parede do fundo (z = 0), parede direita (x = 10) e teto (y = 6).
static void addPlainWalls(Scene& scene, const Palette& p)
{
    addBox(scene, "parede_fundo",   p.wall,    Vector3(0, 0, 0), Vector3(ROOM_X, ROOM_Y, WALL));
    addBox(scene, "parede_direita", p.wall,    Vector3(ROOM_X - WALL, 0, 0), Vector3(WALL, ROOM_Y, ROOM_Z));
    addBox(scene, "teto",           p.ceiling, Vector3(0, ROOM_Y - WALL, 0), Vector3(ROOM_X, WALL, ROOM_Z));
}

// Parede esquerda (x de 0 a 0.2) com a janela VAZADA: 4 caixas em volta da
// abertura z 4.5–7.5, y 2–4.5. O sol entra por esse buraco.
static void addLeftWallWithWindow(Scene& scene, const Palette& p)
{
    using namespace Layout;
    float openingH = WINDOW_Y1 - WINDOW_Y0;          // 2.5
    addBox(scene, "parede_esquerda_baixo",  p.wall, Vector3(0, 0, 0), Vector3(WALL, WINDOW_Y0, ROOM_Z));
    addBox(scene, "parede_esquerda_cima",   p.wall, Vector3(0, WINDOW_Y1, 0),
           Vector3(WALL, ROOM_Y - WINDOW_Y1, ROOM_Z));
    addBox(scene, "parede_esquerda_tras",   p.wall, Vector3(0, WINDOW_Y0, 0),
           Vector3(WALL, openingH, WINDOW_Z0));
    addBox(scene, "parede_esquerda_frente", p.wall, Vector3(0, WINDOW_Y0, WINDOW_Z1),
           Vector3(WALL, openingH, ROOM_Z - WINDOW_Z1));
}

// Moldura branca: 4 ripas finas na face de dentro da parede, CONTORNANDO a
// abertura (não ficam na frente do buraco, para não bloquear o sol).
static void addWindowFrame(Scene& scene, const Palette& p)
{
    using namespace Layout;
    float z0 = WINDOW_Z0 - FRAME_WIDTH, lengthZ = (WINDOW_Z1 - WINDOW_Z0) + 2 * FRAME_WIDTH;
    float openingH = WINDOW_Y1 - WINDOW_Y0;
    addBox(scene, "moldura_baixo",  p.frame, Vector3(WALL, WINDOW_Y0 - FRAME_WIDTH, z0),
           Vector3(FRAME_DEPTH, FRAME_WIDTH, lengthZ));
    addBox(scene, "moldura_cima",   p.frame, Vector3(WALL, WINDOW_Y1, z0),
           Vector3(FRAME_DEPTH, FRAME_WIDTH, lengthZ));
    addBox(scene, "moldura_tras",   p.frame, Vector3(WALL, WINDOW_Y0, z0),
           Vector3(FRAME_DEPTH, openingH, FRAME_WIDTH));
    addBox(scene, "moldura_frente", p.frame, Vector3(WALL, WINDOW_Y0, WINDOW_Z1),
           Vector3(FRAME_DEPTH, openingH, FRAME_WIDTH));
}

// Parede da frente (z de 9.8 a 10) com a porta x 3.5–6.5, y 0–4.5. Fica atrás
// da câmera e fecha o quarto, para a luz do sol só entrar pela janela.
static void addFrontWallWithDoor(Scene& scene, const Palette& p)
{
    using namespace Layout;
    float z = ROOM_Z - WALL;
    addBox(scene, "parede_frente_esq", p.wall, Vector3(0, 0, z), Vector3(DOOR_X0, ROOM_Y, WALL));
    addBox(scene, "parede_frente_dir", p.wall, Vector3(DOOR_X1, 0, z), Vector3(ROOM_X - DOOR_X1, ROOM_Y, WALL));
    addBox(scene, "porta_verga",       p.wall, Vector3(DOOR_X0, DOOR_Y1, z),
           Vector3(DOOR_X1 - DOOR_X0, ROOM_Y - DOOR_Y1, WALL));
}

void SceneBuilder::addRoomShell(Scene& scene, const Palette& p)
{
    addPlainWalls(scene, p);
    addLeftWallWithWindow(scene, p);
    addWindowFrame(scene, p);
    addFrontWallWithDoor(scene, p);
}
