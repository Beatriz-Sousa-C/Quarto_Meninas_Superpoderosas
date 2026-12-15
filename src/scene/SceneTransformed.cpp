// SceneTransformed.cpp  (Beatriz) — peças que mostram as transformações.
//   travesseiro azul  -> rotação em eixo arbitrário (quatérnio)
//   cadeira 2         -> espelho em plano arbitrário
//   pés do criado-mudo -> cisalhamento
//   todas as caixas   -> escala + translação (boxAt)
#include "SceneBuilder.h"
#include "Layout.h"
#include "Matrix4.h"
#include "Mesh.h"
#include "Sphere.h"

// Travesseiros (tabela 4.1): 0.95 x 0.25 x 0.6, um centrado em cada faixa da colcha.
static const Vector3 PILLOW_SIZE(0.95f, 0.25f, 0.6f);
static const float   PILLOW_Y = 0.91f, PILLOW_Z = 0.55f;     // base em y = 0.91; z de 0.55 a 1.15
static const float   MATTRESS_X0 = 3.3f, MATTRESS_WIDTH = 3.4f;   // faixas: 3 x 1.133
static const Vector3 TILT_AXIS(1.f, 0.4f, 0.f);              // eixo oblíquo do travesseiro azul
static const float   TILT_DEGREES = -25.f;                    // negativo: a frente levanta

// Cadeira 1 (tabela 4.1) e plano do espelho da cadeira 2.
static const Vector3 SEAT_MIN(1.2f, 0.6f, 5.8f),  SEAT_SIZE(0.8f, 0.08f, 0.8f);
static const Vector3 BACK_MIN(1.2f, 0.68f, 5.8f), BACK_SIZE(0.08f, 0.8f, 0.8f);
static const float   CHAIR_LEG = 0.07f;                      // pés 0.07 x 0.6 x 0.07
// Braço SÓ do lado direito de quem senta (a pessoa olha para +x, para a mesa;
// a direita dela é +z, o lado virado para a porta). Como a cadeira fica assimétrica,
// a cadeira 2 mostra o braço do lado ESQUERDO de quem senta nela: isso só acontece
// com espelho (det = -1); nenhuma rotação troca direita por esquerda.
static const Vector3 ARM_MIN(1.28f, 0.68f, 6.52f), ARM_SIZE(0.60f, 0.28f, 0.08f);
static const Vector3 MIRROR_POINT(2.8f, 0.f, 6.2f), MIRROR_NORMAL(1.f, 0.f, 1.f);

// Pés do criado-mudo: 0.07 x 0.5 x 0.07, nos cantos do corpo (x 7.2–8.4, z 0.3–1.3).
static const float NS_LEG = 0.07f, NS_LEG_HEIGHT = 0.5f, NS_LEG_INSET = 0.05f;
static const float NS_HALF_X = 0.6f, NS_HALF_Z = 0.5f;   // metade do corpo (1.2 x 1.0)
static const float NS_SHEAR = 0.3f;   // |xy| do cisalhamento

static const float CEILING_LAMP_RADIUS = 0.35f;

// Três travesseiros. O azul gira 25° em torno de um eixo oblíquo que passa pela
// aresta de trás e de baixo dele: M = T(P) · R(q) · T(-P) (Matrix4::rotationAroundAxis).
static void addPillows(Scene& scene, const Palette& p)
{
    const std::string colors[3] = { "verde", "rosa", "azul" };
    float stripeWidth = MATTRESS_WIDTH / 3.f;
    for (int i = 0; i < 3; i++) {
        float centerX = MATTRESS_X0 + stripeWidth * (i + 0.5f);
        Vector3 minCorner(centerX - PILLOW_SIZE.x / 2, PILLOW_Y, PILLOW_Z);
        std::shared_ptr<Mesh> pillow = Mesh::boxAt("travesseiro_" + colors[i], p.pillow,
                                                   minCorner, PILLOW_SIZE);
        if (i == 2) {
            // minCorner está na aresta de trás (z = 0.55) e de baixo (y = 0.91).
            pillow->transform(Matrix4::rotationAroundAxis(minCorner, TILT_AXIS, TILT_DEGREES));
        }
        scene.objects.push_back(pillow);
    }
}

// Cadeira 1: assento, encosto, braço direito e 4 pés sob os cantos do assento.
// Devolve as 7 peças para a cadeira 2 copiar.
static std::vector<std::shared_ptr<Mesh>> addChair1(Scene& scene, const Palette& p)
{
    float x0 = SEAT_MIN.x, x1 = SEAT_MIN.x + SEAT_SIZE.x - CHAIR_LEG;
    float z0 = SEAT_MIN.z, z1 = SEAT_MIN.z + SEAT_SIZE.z - CHAIR_LEG;
    Vector3 legSize(CHAIR_LEG, SEAT_MIN.y, CHAIR_LEG);       // do piso até o assento
    std::vector<std::shared_ptr<Mesh>> pieces = {
        Mesh::boxAt("cadeira1_assento", p.furniture, SEAT_MIN, SEAT_SIZE),
        Mesh::boxAt("cadeira1_encosto", p.furniture, BACK_MIN, BACK_SIZE),
        Mesh::boxAt("cadeira1_braco", p.furniture, ARM_MIN, ARM_SIZE),
        Mesh::boxAt("cadeira1_pe1", p.furniture, Vector3(x0, 0, z0), legSize),
        Mesh::boxAt("cadeira1_pe2", p.furniture, Vector3(x1, 0, z0), legSize),
        Mesh::boxAt("cadeira1_pe3", p.furniture, Vector3(x0, 0, z1), legSize),
        Mesh::boxAt("cadeira1_pe4", p.furniture, Vector3(x1, 0, z1), legSize)
    };
    for (const std::shared_ptr<Mesh>& piece : pieces) scene.objects.push_back(piece);
    return pieces;
}

// Cadeira 2: CÓPIA de cada peça da cadeira 1, espelhada no plano que passa pela
// mesa (2.8, 0, 6.2) com normal (1, 0, 1). O centro (1.6, ·, 6.2) vai para (2.8, ·, 7.4).
// O braço (direita da cadeira 1, lado +z) vai para x = 2.40 a 2.48: o lado ESQUERDO de
// quem senta na cadeira 2 (que olha para -z, para a mesa).
// O espelho tem det = -1: o Mesh::transform chama flipFaces e as normais continuam para fora.
static void addChair2(Scene& scene, const std::vector<std::shared_ptr<Mesh>>& chair1)
{
    Matrix4 M = Matrix4::mirror(MIRROR_POINT, MIRROR_NORMAL);
    for (const std::shared_ptr<Mesh>& piece : chair1) {
        std::shared_ptr<Mesh> copy = std::make_shared<Mesh>(*piece);   // cópia independente
        copy->name = "cadeira2" + piece->name.substr(std::string("cadeira1").size());
        copy->transform(M);
        scene.objects.push_back(copy);
    }
}

// 4 pés do criado-mudo, cisalhados para "abrir" para fora embaixo.
// Cisalhamento no plano xy na direção x: x' = x + xy (y - yTopo), em torno do TOPO
// do pé: M = T(topo) · Sh(xy) · T(-topo). O topo fica preso no corpo e o pé
// embaixo (y - yTopo = -0.5) anda -0.5 xy: xy = -0.3 no lado +x leva +0.15 para fora.
static void addNightstandLegs(Scene& scene, const Palette& p)
{
    const Vector3 c = Layout::NIGHTSTAND_CENTER;
    float xs[2] = { c.x - NS_HALF_X + NS_LEG_INSET, c.x + NS_HALF_X - NS_LEG_INSET - NS_LEG };   // lado -x, lado +x
    float zs[2] = { c.z - NS_HALF_Z + NS_LEG_INSET, c.z + NS_HALF_Z - NS_LEG_INSET - NS_LEG };
    int number = 1;
    for (int i = 0; i < 2; i++) {
        float xy = (i == 0) ? NS_SHEAR : -NS_SHEAR;            // +0.3 no lado -x, -0.3 no lado +x
        for (int j = 0; j < 2; j++) {
            std::shared_ptr<Mesh> leg = Mesh::boxAt("criado_mudo_pe" + std::to_string(number++),
                p.furniture, Vector3(xs[i], 0, zs[j]), Vector3(NS_LEG, NS_LEG_HEIGHT, NS_LEG));
            Vector3 top(xs[i] + NS_LEG / 2, NS_LEG_HEIGHT, zs[j] + NS_LEG / 2);
            leg->transform(Matrix4::translation(top.x, top.y, top.z) * Matrix4::shear(xy, 0, 0, 0, 0, 0)
                           * Matrix4::translation(-top.x, -top.y, -top.z));
            scene.objects.push_back(leg);
        }
    }
}

void SceneBuilder::addTransformedPieces(Scene& scene, const Palette& p)
{
    addPillows(scene, p);
    std::vector<std::shared_ptr<Mesh>> chair1 = addChair1(scene, p);
    addChair2(scene, chair1);
    addNightstandLegs(scene, p);
    // Luminária de teto: esfera encostada no teto (centro 5.45 + raio 0.35 = 5.8).
    // Ela NÃO faz sombra (castsShadow = false): a luz pontual fica logo abaixo dela e,
    // bloqueando os raios de sombra que sobem, a esfera pintava uma mancha escura no teto.
    std::shared_ptr<Sphere> lamp = std::make_shared<Sphere>("luminaria_teto", Layout::CEILING_LAMP,
                                                            CEILING_LAMP_RADIUS, p.lampShade);
    lamp->castsShadow = false;
    scene.objects.push_back(lamp);
}
