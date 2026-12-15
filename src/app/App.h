// App.h  (Lara) — substitui o Display::show do professor
// Janela GLFW de 850x500: imagem do ray casting (500x500) à esquerda e
// painel do Dear ImGui (350 de largura) à direita.
// A classe é implementada em três arquivos:
//   App.cpp       laço principal, clique (pick), teclado, salvar PNG
//   Display.cpp   desenho da imagem com glDrawPixels (veio do Display do professor)
//   AppPanels.cpp painéis do ImGui (câmera, projeção, luzes, objeto selecionado)
#pragma once
#include <string>
#include "Scene.h"
#include "Renderer.h"
#include "Framebuffer.h"

struct GLFWwindow;

class App {
public:
    static const int IMAGE_SIZE   = 500;   // imagem final 500x500 (barema: pelo menos 500x500)
    static const int PREVIEW_SIZE = 250;   // prévia enquanto os controles mudam
    static const int PANEL_WIDTH  = 350;
    static constexpr float CAMERA_STEP = 0.25f;   // quanto W, A, S, D, E, C andam (unidades do mundo)
    static constexpr float CAMERA_TILT = 5.f;     // quantos graus as setas inclinam ou viram

    explicit App(const std::string& assetsDir);
    int run();                             // abre a janela e roda até fechar

private:
    std::string assetsDir;
    Scene       scene;
    Renderer    renderer;
    Framebuffer image{IMAGE_SIZE, IMAGE_SIZE};   // o que está na tela (500 ou 250)
    GLFWwindow* window = nullptr;
    bool        dirty      = true;       // algo mudou: renderizar a prévia
    bool        wantFinal  = true;       // renderizar 500x500 no próximo quadro
    std::string viewName   = "perspectiva_1pf";   // nome usado ao salvar o PNG

    // Pick (objeto clicado)
    int         selected = -1;
    HitRecord   pickHit;
    bool        openSelection = false;   // abre o painel do objeto depois de um clique

    // Parâmetros digitados no painel de transformações
    float translateBy[3] = {0.5f, 0.f, 0.f};
    int   rotationAxis   = 1;            // 0 = x, 1 = y, 2 = z
    float rotationDeg    = 30.f;
    float axisPoint[3]   = {0.f, 0.f, 0.f};
    float axisDir[3]     = {1.f, 0.4f, 0.f};
    float axisDeg        = 25.f;
    float scaleBy[3]     = {1.2f, 1.2f, 1.2f};
    float shearBy[6]     = {0.3f, 0.f, 0.f, 0.f, 0.f, 0.f};   // xy, xz, yx, yz, zx, zy
    float mirrorPoint[3] = {2.8f, 0.f, 6.2f};
    float mirrorNormal[3]= {1.f, 0.f, 1.f};
    // Ao clicar num objeto, axisPoint e mirrorPoint passam a ser o CENTRO dele:
    // o eixo e o plano passam pelo objeto e ele gira/espelha "no lugar".

    // Resultado da última transformação do painel (aparece embaixo dos botões)
    std::string statusMessage;
    bool        statusIsWarning = false;

    // App.cpp
    bool initWindow();
    void shutdown();
    void renderIfNeeded();
    void handleClick(double x, double y);
    void handleKey(int key, int mods);
    void moveCamera(int key);            // W, A, S, D, E, C: anda com a câmera (translação)
    void tiltCamera(float degrees);      // setas cima/baixo: inclina a visada (rotação)
    void turnCamera(float degrees);      // setas esquerda/direita: vira a visada (rotação)
    void applyPreset(int presetNumber);
    void zoomWindow(float factor);
    void applyToSelected(const Matrix4& M, const std::string& action);
    void mirrorCopyOfSelected(const Matrix4& M);   // espelho numa CÓPIA (o original fica)
    Vector3 selectedCenter() const;
    void restoreScene();
    void savePng();
    static void mouseButtonCallback(GLFWwindow* w, int button, int action, int mods);
    static void keyCallback(GLFWwindow* w, int key, int scancode, int action, int mods);

    // Display.cpp
    void drawImage();

    // AppPanels.cpp
    void drawPanel();
    void drawCameraPanel();
    void drawProjectionPanel();
    void drawLightsPanel();
    void drawSelectionPanel();
    void drawRigidTransforms();          // transladar, girar em x/y/z, girar em eixo arbitrário
    void drawShapeTransforms();          // escalar, cisalhar, espelhar
    void drawStatus();                   // resultado da última transformação
    void drawMaterialEditor();           // cor e brilho do objeto clicado
};
