// CONTRATO DA EQUIPE — versão 6 (14/12/2026)
// Mudanças em relação à versão 1 (fidelidade ao material do professor; levar à equipe):
//   1) Mesh: estrutura da aula (listas de vértices, ARESTAS e faces; face = 3 arestas).
//      Face passou de {a, b, c, normal} para {e1, e2, e3, normal}; novos membros:
//      Edge, edges, faceVertices(), addTriangle(), findOrAddEdge(). flipFaces troca e1 <-> e2.
//   2) Object.h: os transform() ficam em src/math/ObjectTransforms.cpp (antes dizia src/).
//   3) (v3) Quaternion na notação do professor: q = (v, w), com Vector3 v e float w.
//      Antes: Quaternion(float w, float x, float y, float z). Produto = eq. 11; matriz = eq. 27.
//   4) (v4) Matrix4::normalMatrix() = (M^-1)^T (matriz das normais do professor) e
//      Mesh::recomputeBounds(). O Mesh::transform leva as normais com (M^-1)^T.
//   5) (v5) Camera na notação da aula 12: base ic, jc, kc (antes u, v, w) e as matrizes
//      cameraToWorld() (M_c->w) e worldToCamera() (M_w->c).
//   6) (v6) Object::castsShadow (padrão true). false = não bloqueia raios de sombra;
//      só a esfera da luminária de teto usa (a luz pontual fica logo abaixo dela).
// Os arquivos de header/ no repositório já estão nesta versão.

// ===== header/AABB.h  (dono: Pessoa 1)
#pragma once
#include <limits>
#include "Vector3.h"
#include "Ray.h"

// Caixa envolvente alinhada aos eixos. Serve para:
//  (1) acelerar a malha: se o raio não acerta a caixa, não testa os triângulos;
//  (2) verificar o 1º octante: bounds().min precisa ter x, y, z >= 0.
class AABB {
public:
    Vector3 min, max;
    AABB();                                     // caixa "vazia": min = +inf, max = -inf
    AABB(const Vector3& min, const Vector3& max);
    void expand(const Vector3& p);              // aumenta a caixa para conter p
    bool hitByRay(const Ray& ray, float tMin, float tMax) const;  // método das placas (slabs)
};

// ===== header/Texture.h  (dono: Pessoa 1)
#pragma once
#include <string>
#include <vector>
#include "Color.h"

// Imagem carregada com stb_image. (u, v) em [0,1] com repetição (tiling).
class Texture {
    int width_ = 0, height_ = 0;
    std::vector<unsigned char> pixels_;         // RGB, 3 bytes por pixel
public:
    float tilesU = 1.f, tilesV = 1.f;           // quantas vezes a imagem se repete
    bool  loadFromFile(const std::string& path);
    Color sample(float u, float v) const;       // vizinho mais próximo; cor em [0,1]
};

// ===== header/Material.h  (dono: Pessoa 1)
#pragma once
#include <string>
#include "Color.h"

class Texture;

class Material {
public:
    std::string    name;
    Color          ka, kd, ks;
    float          shininess = 8.f;
    const Texture* texture   = nullptr;         // se != nullptr, a textura substitui ka e kd
    Material();
    Material(const std::string& name, const Color& ka, const Color& kd,
             const Color& ks, float shininess, const Texture* texture = nullptr);
};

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

// ===== header/Matrix4.h  (dono: Pessoa 2)
// CONTRATO v4 (08/12/2026): + normalMatrix().
#pragma once
#include "Vector3.h"

// Matriz 4x4 em coordenadas homogêneas. m[linha][coluna].
// Composição: (A * B) aplicada a p = A(B(p)) -> B é aplicada primeiro.
class Matrix4 {
public:
    float m[4][4];
    Matrix4();                                  // identidade
    Matrix4 operator*(const Matrix4& B) const;
    Vector3 applyToPoint (const Vector3& p) const;   // w = 1 (translação afeta)
    Vector3 applyToVector(const Vector3& v) const;   // w = 0 (translação não afeta)
    float   determinant3x3() const;             // < 0 => a transformação espelha
    // (v4) Matriz das normais do professor: (M^-1)^T no bloco 3x3; última linha e
    // coluna da identidade. n' = normalMatrix().applyToVector(n), depois normalizar.
    Matrix4 normalMatrix() const;
    bool    isSimilarity(float& uniformScale) const; // só rotação/translação/espelho/escala uniforme?

    static Matrix4 translation(float tx, float ty, float tz);
    static Matrix4 scale(float sx, float sy, float sz);
    static Matrix4 rotationX(float degrees);
    static Matrix4 rotationY(float degrees);
    static Matrix4 rotationZ(float degrees);
    // Eixo arbitrário que passa por pointOnAxis, via quatérnio: T(P) * R(q) * T(-P)
    static Matrix4 rotationAroundAxis(const Vector3& pointOnAxis,
                                      const Vector3& axisDirection, float degrees);
    // x' = x + xy*y + xz*z ;  y' = yx*x + y + yz*z ;  z' = zx*x + zy*y + z
    static Matrix4 shear(float xy, float xz, float yx, float yz, float zx, float zy);
    // Espelho no plano (ponto P0, normal n):  T(P0) * (I - 2 n n^T) * T(-P0)
    static Matrix4 mirror(const Vector3& pointOnPlane, const Vector3& planeNormal);
};

// ===== header/Quaternion.h  (dono: Pessoa 2)
// CONTRATO ALTERADO em 08/12/2026 (versão 3): o quatérnio segue a notação do texto
// "Rotações Usando Quatérnios" do professor: q = (v, w), parte vetorial v e parte
// escalar w. Antes era Quaternion(w, x, y, z). Ver docs/memoria_pessoa2.md.
#pragma once
#include "Vector3.h"
#include "Matrix4.h"

class Quaternion {
public:
    Vector3 v;                                  // parte vetorial: v = vx i + vy j + vz k
    float   w;                                  // parte escalar
    Quaternion(const Vector3& v, float w);
    // q = (sen(θ/2) u, cos(θ/2)), u = eixo normalizado: gira θ graus (eq. 4 com θ/2)
    static Quaternion fromAxisAngle(const Vector3& axis, float degrees);
    Quaternion operator*(const Quaternion& qR) const;   // operação ⋄ entre quatérnios (eq. 11)
    Quaternion conjugate() const;                       // q* = (-v, w) (eq. 2)
    Vector3    rotate(const Vector3& p) const;          // q ⋄ (p, 0) ⋄ q* (eq. 18; usado nos testes)
    Matrix4    toMatrix() const;                        // matriz da eq. 27 (caixa-preta 2)
};

// ===== header/Object.h  (compartilhado)
#pragma once
#include <string>
#include "Ray.h"
#include "HitRecord.h"
#include "AABB.h"

class Matrix4;

class Object {
public:
    std::string name;                           // ex.: "cadeira_espelhada_assento" (usado no pick)
    Material    material;
    bool        castsShadow = true;             // (v6) false: não bloqueia raios de sombra
    virtual ~Object() = default;
    // Preenche hit e devolve true se houver interseção com tMin < t < tMax.
    virtual bool intersect(const Ray& ray, float tMin, float tMax, HitRecord& hit) const = 0;
    virtual AABB bounds() const = 0;            // caixa envolvente em coordenadas do mundo
    // Implementações de transform() ficam TODAS em src/math/ObjectTransforms.cpp (dono: Pessoa 2).
    virtual void transform(const Matrix4& M) = 0;
};

// ===== header/Sphere.h  (dono: Pessoa 1, já existe — adaptar)
#pragma once
#include "Object.h"

class Sphere : public Object {
public:
    Vector3 center;
    float   radius;
    Sphere(const std::string& name, const Vector3& center, float radius, const Material& m);
    bool intersect(const Ray&, float, float, HitRecord&) const override;
    AABB bounds() const override;
    void transform(const Matrix4& M) override;  // só aceita similaridade
};

// ===== header/Cylinder.h  (dono: Pessoa 1)
#pragma once
#include "Object.h"

class Cylinder : public Object {
public:
    Vector3 baseCenter;                         // centro da base
    Vector3 axis;                               // direção do eixo (unitária), da base para o topo
    float   height, radius;
    bool    hasCaps;                            // tampas (base e topo)
    Cylinder(const std::string& name, const Vector3& baseCenter, const Vector3& axis,
             float height, float radius, const Material& m, bool hasCaps = true);
    bool intersect(const Ray&, float, float, HitRecord&) const override;
    AABB bounds() const override;
    void transform(const Matrix4& M) override;  // só aceita similaridade
};

// ===== header/Cone.h  (dono: Pessoa 1)
#pragma once
#include "Object.h"

class Cone : public Object {
public:
    Vector3 baseCenter;                         // centro da base
    Vector3 axis;                               // unitário, da base para o vértice
    float   height, radius;                     // vértice V = baseCenter + height * axis
    bool    hasBase;                            // false na cúpula do abajur (aberta embaixo)
    Cone(const std::string& name, const Vector3& baseCenter, const Vector3& axis,
         float height, float radius, const Material& m, bool hasBase = true);
    bool intersect(const Ray&, float, float, HitRecord&) const override;
    AABB bounds() const override;
    void transform(const Matrix4& M) override;  // só aceita similaridade
};

// ===== header/Quad.h  (dono: Pessoa 1) — usado no piso texturizado
#pragma once
#include "Object.h"

// Paralelogramo finito: P = corner + s*edgeU + t*edgeV, com 0<=s<=1 e 0<=t<=1.
// (s, t) viram diretamente as coordenadas de textura (u, v).
class Quad : public Object {
public:
    Vector3 corner, edgeU, edgeV;
    Quad(const std::string& name, const Vector3& corner,
              const Vector3& edgeU, const Vector3& edgeV, const Material& m);
    bool intersect(const Ray&, float, float, HitRecord&) const override;
    AABB bounds() const override;
    void transform(const Matrix4& M) override;  // aceita qualquer transformação afim
};

// ===== header/Mesh.h  (dono: Pessoa 1)
// CONTRATO ALTERADO em 08/12/2026: a malha passou a seguir a estrutura da aula
// (lista de vértices + lista de arestas + lista de faces; cada face aponta para
// 3 arestas). Ver docs/memoria_pessoa1.md, seção "Mudanças no contrato".
// CONTRATO v4 (08/12/2026): + recomputeBounds(); o transform() passa a levar as
// normais com a matriz (M^-1)^T do professor (ver docs/memoria_pessoa2.md).
#pragma once
#include <memory>
#include <vector>
#include "Object.h"

class Mesh : public Object {
public:
    // Aresta: índices dos seus 2 vértices na lista de vértices.
    struct Edge { int v1, v2; };
    // Face triangular: índices das suas 3 arestas na lista de arestas, listadas
    // em sequência ANTI-HORÁRIA vista de fora (como na aula 08-11).
    struct Face { int e1, e2, e3; Vector3 normal; };

    std::vector<Vector3> vertices;              // lista de vértices
    std::vector<Edge>    edges;                 // lista de arestas
    std::vector<Face>    faces;                 // lista de faces
    AABB                 box;                   // recalculada em recomputeNormalsAndBounds()

    bool intersect(const Ray&, float, float, HitRecord&) const override;
    AABB bounds() const override;
    void transform(const Matrix4& M) override;  // aceita QUALQUER afim (cisalhamento, espelho...)
    void recomputeNormalsAndBounds();           // normais pela regra da mão direita + caixa
    void recomputeBounds();                     // (v4) só a caixa envolvente
    void flipFaces();                           // troca e1 <-> e2; chamado após espelho (det < 0)

    // Algoritmo do professor: a partir das arestas da face, acha os vértices
    // V1 (comum às arestas 1 e 2), V2 e V3 em ordem anti-horária.
    void faceVertices(const Face& face, int& v1, int& v2, int& v3) const;
    // Acrescenta o triângulo a -> b -> c (anti-horário visto de fora),
    // criando as arestas que ainda não existem.
    void addTriangle(int a, int b, int c);
    // Índice da aresta {v1, v2} na lista; cria a aresta se ela não existir.
    int  findOrAddEdge(int v1, int v2);

    // Cubo unitário [0,1]^3: 8 vértices, 18 arestas e 12 triângulos.
    static std::shared_ptr<Mesh> unitBox(const std::string& name, const Material& m);
    // unitBox -> escala(size) -> translação(minCorner). Usa Matrix4 (Pessoa 2).
    static std::shared_ptr<Mesh> boxAt(const std::string& name, const Material& m,
                                       const Vector3& minCorner, const Vector3& size);
};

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

// ===== header/PointLight.h  (dono: Pessoa 2)
#pragma once
#include "Light.h"

class PointLight : public Light {
public:
    Vector3 position;
    PointLight(const std::string& name, const Vector3& position, const Color& intensity);
    Vector3 directionToLight(const Vector3& P) const override;
    float   distanceToLight (const Vector3& P) const override;
    Color   intensityAt     (const Vector3& P) const override;
};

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

// ===== header/DirectionalLight.h  (dono: Pessoa 2)
#pragma once
#include "Light.h"

class DirectionalLight : public Light {
public:
    Vector3 direction;                          // sentido em que a luz VIAJA (do sol para a cena)
    DirectionalLight(const std::string& name, const Vector3& direction, const Color& intensity);
    Vector3 directionToLight(const Vector3& P) const override;   // = -direction
    float   distanceToLight (const Vector3& P) const override;   // infinito
    Color   intensityAt     (const Vector3& P) const override;   // constante
};

// ===== header/Camera.h  (dono: Pessoa 3)
// CONTRATO v5 (08/12/2026): a base da câmera usa a notação da aula 12 do professor
// (ic, jc, kc no lugar de u, v, w) e ganhou as matrizes M_c->w e M_w->c da aula.
#pragma once
#include "Ray.h"
#include "Matrix4.h"

enum class Projection { Perspective, Orthographic, Oblique };

class Camera {
public:
    Vector3 eye, at, up;                        // E, At e Up (Up é um PONTO: Upv = Up - E)
    float   d = 1.f;                            // distância focal (janela no plano z = -d)
    float   xmin = -1.f, xmax = 1.f, ymin = -1.f, ymax = 1.f;  // janela em coord. de câmera
    Projection projection       = Projection::Perspective;
    float   obliqueAngleDegrees = 45.f;         // ângulo φ da projeção oblíqua
    float   obliqueFactor       = 0.5f;         // L: 1.0 = cavaleira, 0.5 = cabinet
    Vector3 ic, jc, kc;                         // base da câmera (aula 12), calculada em updateBasis

    Camera();
    void    updateBasis();                      // chamar sempre que eye/at/up mudarem
    Matrix4 cameraToWorld() const;              // M_c->w: colunas ic, jc, kc e E
    Matrix4 worldToCamera() const;              // M_w->c: linhas ic, jc, kc e -(ic·E), -(jc·E), -(kc·E)
    Vector3 pixelOnWindow(int col, int row, int width, int height) const; // centro do pixel, no MUNDO
    Ray     rayForPixel  (int col, int row, int width, int height) const;
    void    zoom(float factor);                 // factor < 1: zoom in (janela menor)
};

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

// ===== header/PhongShader.h  (dono: Pessoa 2)
#pragma once
#include "Scene.h"

class PhongShader {
public:
    float eps = 1e-4f;
    Color shade(const Scene& scene, const Ray& ray, const HitRecord& hit) const;
    bool  isInShadow(const Scene& scene, const Vector3& P, const Vector3& N,
                     const Light& light) const;
    Color diffuseAt(const HitRecord& hit) const;  // kd, ou a cor da textura em (u, v)
};

// ===== header/Renderer.h  (dono: Pessoa 3)
#pragma once
#include "Scene.h"
#include "Framebuffer.h"
#include "PhongShader.h"

class Renderer {
public:
    PhongShader shader;
    float eps = 1e-4f;
    bool closestHit(const Scene& scene, const Ray& ray, HitRecord& hit) const;
    void render(const Scene& scene, Framebuffer& fb) const;
    // Pick: índice do objeto em scene.objects atingido pelo pixel, ou -1.
    int  pick(const Scene& scene, int col, int row, int width, int height, HitRecord& hit) const;
};

// ===== header/Layout.h  (compartilhado; escrito na Etapa 0) — planta da cena
#pragma once
#include "Vector3.h"

namespace Layout {
    // Quarto: x de 0 a 10, y de 0 a 6, z de 0 a 10. Paredes com 0.2 de espessura, PARA DENTRO.
    constexpr float ROOM_X = 10.f, ROOM_Y = 6.f, ROOM_Z = 10.f, WALL = 0.2f;
    // Janela vazada na parede esquerda (x de 0 a 0.2)
    constexpr float WINDOW_Z0 = 4.5f, WINDOW_Z1 = 7.5f, WINDOW_Y0 = 2.0f, WINDOW_Y1 = 4.5f;
    // Porta na parede da frente (z de 9.8 a 10)
    constexpr float DOOR_X0 = 3.5f, DOOR_X1 = 6.5f, DOOR_Y1 = 4.5f;
    // Centros de referência dos móveis (y = 0 é o piso)
    const Vector3 BED_CENTER       {5.0f, 0.f, 2.3f};
    const Vector3 NIGHTSTAND_CENTER{7.8f, 0.f, 0.8f};
    const Vector3 TABLE_CENTER     {2.8f, 0.f, 6.2f};
    const Vector3 RUG_CENTER       {6.0f, 0.f, 6.0f};
    const Vector3 CEILING_LAMP     {5.0f, 5.45f, 5.0f};  // esfera r = 0.35 encostada no teto
}

// ===== header/Palette.h  (dono: Pessoa 1)
#pragma once
#include <string>
#include "Scene.h"

struct Palette {
    Material wall, floor, ceiling, frame;           // estrutura
    Material sheetGreen, sheetPink, sheetBlue;      // colcha: Docinho, Florzinha, Lindinha
    Material pillow, bedFrame, furniture, rug;      // móveis
    Material lampShade, metal, knob;                // abajur e detalhes
};
// Cria os materiais e carrega a(s) textura(s) em scene.textures.
Palette makePalette(Scene& scene, const std::string& assetsDir);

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

// ===== header/OctantCheck.h  (dono: Pessoa 2)
#pragma once
#include "Scene.h"

// Imprime cada objeto cuja bounds().min tenha coordenada negativa. true = tudo no 1º octante.
bool checkFirstOctant(const Scene& scene);
