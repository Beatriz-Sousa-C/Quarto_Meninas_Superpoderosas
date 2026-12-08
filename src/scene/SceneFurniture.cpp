// SceneFurniture.cpp  (dono: Pessoa 1) — móveis principais (tabela 4.1 do plano).
//
// Convenções: y = 0 é o piso; boxAt(nome, material, cantoMínimo, tamanho);
// cilindros e cones por base Cb, eixo dc, altura H e raio R.
// Superfícies que se tocam e ficam visíveis levam folga de 0.005 a 0.01
// (ex.: tapete em y = 0.01) para não dar "briga" de superfícies coplanares.
// Peças da Pessoa 2 (paredes, travesseiros, cadeiras, pés do criado-mudo,
// luminária de teto) ficam em SceneRoom.cpp e SceneTransformed.cpp.
#include "SceneBuilder.h"
#include "Layout.h"
#include "Matrix4.h"
#include "Mesh.h"
#include "Quad.h"
#include "Sphere.h"
#include "Cylinder.h"
#include "Cone.h"

// ------------------------- medidas (tabela 4.1) -------------------------
static const Vector3 UP(0.f, 1.f, 0.f);                  // eixo vertical dos cilindros e cones

// Cama (centro em x = Layout::BED_CENTER.x = 5)
static const Vector3 HEADBOARD_MIN (3.2f, 0.f,  0.2f), HEADBOARD_SIZE(3.6f, 1.8f, 0.2f);
static const float   HEADBOARD_DISK_RADIUS = 1.8f;      // topo arredondado até y = 1.8 + 1.8 = 3.6
static const Vector3 FRAME_MIN     (3.2f, 0.f,  0.4f), FRAME_SIZE    (3.6f, 0.5f, 4.0f);
static const Vector3 MATTRESS_MIN  (3.3f, 0.5f, 0.45f), MATTRESS_SIZE(3.4f, 0.4f, 3.9f);
static const float   SPREAD_Y0 = 0.905f, SPREAD_Y1 = 0.955f;   // colcha 0.005 acima do colchão
static const float   SPREAD_Z0 = 1.5f,   SPREAD_Z1 = 4.4f;
static const float   DRAPE_Y0  = 0.55f,  DRAPE_DEPTH = 0.03f;  // barra que cai no pé da cama

// Coração na cabeceira (detalhe de direção de arte, inspirado na imagem de referência)
static const Vector3 HEART_CENTER(5.f, 2.5f, 0.405f);    // 0.005 à frente do disco (z = 0.4)
static const float   HEART_SIDE = 0.7f, HEART_THICKNESS = 0.02f;

// Criado-mudo (centro em Layout::NIGHTSTAND_CENTER) e abajur
static const Vector3 NIGHTSTAND_SIZE(1.2f, 0.9f, 1.0f);
static const float   NIGHTSTAND_LEG_HEIGHT = 0.5f;       // corpo começa em y = 0.5 (pés: Pessoa 2)
static const float   KNOB_RADIUS = 0.07f;
static const float   LAMP_BASE_H  = 0.05f, LAMP_BASE_R  = 0.25f;
static const float   LAMP_STEM_H  = 0.40f, LAMP_STEM_R  = 0.04f;
static const float   LAMP_SHADE_Y = 1.80f, LAMP_SHADE_H = 0.50f, LAMP_SHADE_R = 0.35f;

// Mesa (centro em Layout::TABLE_CENTER) e tapete (centro em Layout::RUG_CENTER)
static const float   TABLE_FOOT_H = 0.1f, TABLE_FOOT_R = 0.45f;   // base do pé
static const float   TABLE_LEG_H  = 1.0f, TABLE_LEG_R  = 0.10f;   // pé
static const float   TABLE_TOP_H  = 0.1f, TABLE_TOP_R  = 1.00f;   // tampo: y de 1.1 a 1.2
static const float   RUG_Y = 0.01f, RUG_H = 0.02f, RUG_R = 1.6f;

// ------------------------------- peças -------------------------------

// Piso: Quad com corner (0,0,0), eU = (0,0,10), eV = (10,0,0).
// N = eU x eV = (0,100,0): normal para cima. u anda em z e v anda em x.
static void addFloor(Scene& scene, const Palette& p)
{
    scene.objects.push_back(std::make_shared<Quad>("piso", Vector3(0.f, 0.f, 0.f),
        Vector3(0.f, 0.f, Layout::ROOM_Z), Vector3(Layout::ROOM_X, 0.f, 0.f), p.floor));
}

// Cabeceira = caixa (parte reta) + disco (topo arredondado).
// O disco nasce na origem, deitado (eixo y), e é colocado no lugar com
// transformações: 1º rotationX(90) levanta o eixo de (0,1,0) para (0,0,1);
// 2º translation(5, 1.8, 0.2) leva o centro da base para trás da cama.
static void addHeadboard(Scene& scene, const Palette& p)
{
    scene.objects.push_back(Mesh::boxAt("cabeceira", p.bedFrame, HEADBOARD_MIN, HEADBOARD_SIZE));

    std::shared_ptr<Cylinder> disk = std::make_shared<Cylinder>("cabeceira_disco",
        Vector3(0.f, 0.f, 0.f), UP, HEADBOARD_SIZE.z, HEADBOARD_DISK_RADIUS, p.bedFrame);
    disk->transform(Matrix4::rotationX(90.f));
    disk->transform(Matrix4::translation(Layout::BED_CENTER.x, HEADBOARD_SIZE.y, HEADBOARD_MIN.z));
    scene.objects.push_back(disk);
}

// Coração = quadrado girado 45° (losango) + dois discos sobre os lados de cima.
// O quadrado gira em torno do PRÓPRIO centro c: M = T(c) · Rz(45) · T(-c)
// (leva c para a origem, gira em z e devolve; a matriz da direita age primeiro).
static void addHeadboardHeart(Scene& scene, const Palette& p)
{
    const Vector3 c = HEART_CENTER;
    std::shared_ptr<Mesh> square = Mesh::boxAt("cabeceira_coracao", p.furniture,
        Vector3(c.x - HEART_SIDE / 2, c.y - HEART_SIDE / 2, c.z),
        Vector3(HEART_SIDE, HEART_SIDE, HEART_THICKNESS));
    square->transform(Matrix4::translation(c.x, c.y, c.z) * Matrix4::rotationZ(45.f)
                      * Matrix4::translation(-c.x, -c.y, -c.z));
    scene.objects.push_back(square);

    // Depois do giro, o meio de cada lado de cima fica a (lado/2)/sqrt(2) do centro,
    // na diagonal. Um disco de raio lado/2 em cada um forma os dois "lóbulos".
    float offset = HEART_SIDE / (2.f * 1.41421356f);
    const Vector3 towardViewer(0.f, 0.f, 1.f);
    scene.objects.push_back(std::make_shared<Cylinder>("cabeceira_coracao_esq",
        Vector3(c.x - offset, c.y + offset, c.z), towardViewer, HEART_THICKNESS, HEART_SIDE / 2, p.furniture));
    scene.objects.push_back(std::make_shared<Cylinder>("cabeceira_coracao_dir",
        Vector3(c.x + offset, c.y + offset, c.z), towardViewer, HEART_THICKNESS, HEART_SIDE / 2, p.furniture));
}

// Estrado, colchão e colcha em 3 faixas: verde (Docinho), rosa (Florzinha), azul (Lindinha).
// Cada faixa tem uma "barra" vertical no pé da cama, para as 3 cores aparecerem de frente.
static void addBedBody(Scene& scene, const Palette& p)
{
    scene.objects.push_back(Mesh::boxAt("estrado", p.bedFrame, FRAME_MIN, FRAME_SIZE));
    // Colchão: a tabela 4.2 não define material; a equipe escolheu o azul da colcha.
    scene.objects.push_back(Mesh::boxAt("colchao", p.sheetBlue, MATTRESS_MIN, MATTRESS_SIZE));

    const std::string colors[3]    = { "verde", "rosa", "azul" };
    const Material*   materials[3] = { &p.sheetGreen, &p.sheetPink, &p.sheetBlue };
    float stripeWidth = MATTRESS_SIZE.x / 3.f;           // 3.4 / 3 = 1.133
    for (int i = 0; i < 3; i++) {
        float x0 = MATTRESS_MIN.x + i * stripeWidth;
        scene.objects.push_back(Mesh::boxAt("colcha_faixa_" + colors[i], *materials[i],
            Vector3(x0, SPREAD_Y0, SPREAD_Z0),
            Vector3(stripeWidth, SPREAD_Y1 - SPREAD_Y0, SPREAD_Z1 - SPREAD_Z0)));
        scene.objects.push_back(Mesh::boxAt("colcha_barra_" + colors[i], *materials[i],
            Vector3(x0, DRAPE_Y0, SPREAD_Z1),
            Vector3(stripeWidth, SPREAD_Y1 - DRAPE_Y0, DRAPE_DEPTH)));
    }
}

// Corpo do criado-mudo (malha) e puxador (esfera) na frente.
static void addNightstand(Scene& scene, const Palette& p)
{
    const Vector3 center = Layout::NIGHTSTAND_CENTER;
    Vector3 bodyMin(center.x - NIGHTSTAND_SIZE.x / 2, NIGHTSTAND_LEG_HEIGHT,
                    center.z - NIGHTSTAND_SIZE.z / 2);
    scene.objects.push_back(Mesh::boxAt("criado_mudo", p.furniture, bodyMin, NIGHTSTAND_SIZE));

    // Puxador encostado na face da frente (z = 1.3), na metade da altura do corpo.
    float frontZ = bodyMin.z + NIGHTSTAND_SIZE.z;
    Vector3 knobCenter(center.x, bodyMin.y + NIGHTSTAND_SIZE.y / 2, frontZ + KNOB_RADIUS);
    scene.objects.push_back(std::make_shared<Sphere>("criado_mudo_puxador", knobCenter,
                                                     KNOB_RADIUS, p.knob));
}

// Abajur sobre o criado-mudo: base (cilindro), haste (cilindro) e cúpula (cone SEM base,
// para a luz spot da Pessoa 2, que fica dentro dela, sair por baixo).
static void addLamp(Scene& scene, const Palette& p)
{
    const float x = Layout::NIGHTSTAND_CENTER.x, z = Layout::NIGHTSTAND_CENTER.z;
    float top = NIGHTSTAND_LEG_HEIGHT + NIGHTSTAND_SIZE.y;           // tampo do criado-mudo: 1.4
    scene.objects.push_back(std::make_shared<Cylinder>("abajur_base",
        Vector3(x, top, z), UP, LAMP_BASE_H, LAMP_BASE_R, p.metal));
    scene.objects.push_back(std::make_shared<Cylinder>("abajur_haste",
        Vector3(x, top + LAMP_BASE_H, z), UP, LAMP_STEM_H, LAMP_STEM_R, p.metal));
    scene.objects.push_back(std::make_shared<Cone>("abajur_cupula",
        Vector3(x, LAMP_SHADE_Y, z), UP, LAMP_SHADE_H, LAMP_SHADE_R, p.lampShade, false));
}

// Mesa redonda = 3 cilindros empilhados: base do pé, pé e tampo.
static void addTable(Scene& scene, const Palette& p)
{
    const float x = Layout::TABLE_CENTER.x, z = Layout::TABLE_CENTER.z;
    float legY = TABLE_FOOT_H;                 // o pé começa em cima da base: y = 0.1
    float topY = legY + TABLE_LEG_H;           // o tampo começa em cima do pé: y = 1.1
    scene.objects.push_back(std::make_shared<Cylinder>("mesa_base",
        Vector3(x, 0.f, z), UP, TABLE_FOOT_H, TABLE_FOOT_R, p.furniture));
    scene.objects.push_back(std::make_shared<Cylinder>("mesa_pe",
        Vector3(x, legY, z), UP, TABLE_LEG_H, TABLE_LEG_R, p.furniture));
    scene.objects.push_back(std::make_shared<Cylinder>("mesa_tampo",
        Vector3(x, topY, z), UP, TABLE_TOP_H, TABLE_TOP_R, p.furniture));
}

// Tapete redondo: cilindro bem fino, 0.01 acima do piso.
static void addRug(Scene& scene, const Palette& p)
{
    const Vector3 c = Layout::RUG_CENTER;
    scene.objects.push_back(std::make_shared<Cylinder>("tapete",
        Vector3(c.x, RUG_Y, c.z), UP, RUG_H, RUG_R, p.rug));
}

void SceneBuilder::addFurniture(Scene& scene, const Palette& p)
{
    addFloor(scene, p);
    addHeadboard(scene, p);
    addHeadboardHeart(scene, p);
    addBedBody(scene, p);
    addNightstand(scene, p);
    addLamp(scene, p);
    addTable(scene, p);
    addRug(scene, p);
}
