// App.cpp  (Lara) — laço principal, pick, teclado e salvar PNG.
#define GL_SILENCE_DEPRECATION
#include "App.h"
#include <GLFW/glfw3.h>
#include <filesystem>
#include <iostream>
#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl2.h"
#define STB_IMAGE_WRITE_IMPLEMENTATION     // só neste .cpp: gera o código do stb_image_write
#include "stb_image_write.h"
#include <cstdio>
#include "SceneBuilder.h"
#include "CameraPresets.h"
#include "Mesh.h"
#include "Quad.h"
#include "Sphere.h"
#include "Cylinder.h"
#include "Cone.h"

App::App(const std::string& assetsDir)
    : assetsDir(assetsDir), scene(SceneBuilder::buildBedroom(assetsDir))
{
}

// Cria a janela com contexto OpenGL LEGADO (sem pedir "core profile"): o
// glDrawPixels precisa dele, principalmente no Mac. Depois liga o ImGui.
bool App::initWindow()
{
    if (!glfwInit()) {
        std::cerr << "Nao foi possivel iniciar o GLFW.\n";
        return false;
    }
    glfwWindowHint(GLFW_RESIZABLE, GLFW_FALSE);
    window = glfwCreateWindow(IMAGE_SIZE + PANEL_WIDTH, IMAGE_SIZE, "Quarto das Meninas Superpoderosas",
                              nullptr, nullptr);
    if (window == nullptr) {
        glfwTerminate();
        std::cerr << "Nao foi possivel criar a janela.\n";
        return false;
    }
    glfwMakeContextCurrent(window);
    glfwSwapInterval(1);
    // Nossos callbacks primeiro; o ImGui (install_callbacks = true) chama os nossos depois dos dele.
    glfwSetWindowUserPointer(window, this);
    glfwSetMouseButtonCallback(window, mouseButtonCallback);
    glfwSetKeyCallback(window, keyCallback);
    ImGui::CreateContext();
    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL2_Init();
    return true;
}

void App::shutdown()
{
    ImGui_ImplOpenGL2_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
    glfwDestroyWindow(window);
    glfwTerminate();
}

// Laço: só renderiza quando algo mudou (flag "dirty").
int App::run()
{
    if (!initWindow()) return 1;
    while (!glfwWindowShouldClose(window)) {
        glfwPollEvents();
        renderIfNeeded();
        ImGui_ImplOpenGL2_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();
        drawPanel();
        ImGui::Render();
        drawImage();
        ImGui_ImplOpenGL2_RenderDrawData(ImGui::GetDrawData());
        glfwSwapBuffers(window);
    }
    shutdown();
    return 0;
}

// Prévia de 250x250 (rápida) enquanto se mexe nos controles; 500x500 quando
// pedido (botão "Renderizar 500x500", tecla R, ou antes de salvar).
void App::renderIfNeeded()
{
    if (!dirty && !wantFinal) return;
    int size = wantFinal ? IMAGE_SIZE : PREVIEW_SIZE;
    image = Framebuffer(size, size);
    renderer.render(scene, image);
    dirty     = false;
    wantFinal = false;
}

// Pick: a posição do cursor vem em coordenadas da JANELA (não do framebuffer,
// que no Retina é 2x maior). A imagem ocupa 500x500 unidades da janela, então
// o pixel é (x, y) direto numa imagem de 500x500: o mesmo raio da renderização final.
void App::handleClick(double x, double y)
{
    if (x < 0 || y < 0 || x >= IMAGE_SIZE || y >= IMAGE_SIZE) return;
    selected = renderer.pick(scene, static_cast<int>(x), static_cast<int>(y),
                             IMAGE_SIZE, IMAGE_SIZE, pickHit);
    openSelection = true;
    statusMessage.clear();
    if (selected >= 0) {
        std::cout << "Pick: " << scene.objects[selected]->name << " (t = " << pickHit.t << ")\n";
        // O eixo arbitrário e o plano do espelho começam passando pelo centro do
        // objeto clicado. (Com o eixo pela origem, girar um objeto longe dela o
        // arremessava para fora do quarto, até para baixo do piso.)
        Vector3 c = selectedCenter();
        axisPoint[0]   = c.x;  axisPoint[1]   = c.y;  axisPoint[2]   = c.z;
        mirrorPoint[0] = c.x;  mirrorPoint[1] = c.y;  mirrorPoint[2] = c.z;
    }
}

// Teclado (plano B da interface): 1, 2, 3 presets; P, O, Q projeções;
// + e - zoom; W, A, S, D, E, C andam com a câmera; setas inclinam e viram; R renderiza 500x500;
// Ctrl+S (Cmd+S no Mac) salva PNG.
void App::handleKey(int key, int mods)
{
    Camera& camera = scene.camera;
    bool saveShortcut = (mods & (GLFW_MOD_CONTROL | GLFW_MOD_SUPER)) != 0;
    if (key == GLFW_KEY_S && saveShortcut) savePng();
    else if (key == GLFW_KEY_W || key == GLFW_KEY_A || key == GLFW_KEY_S || key == GLFW_KEY_D
             || key == GLFW_KEY_E || key == GLFW_KEY_C) moveCamera(key);
    else if (key == GLFW_KEY_UP)   tiltCamera( CAMERA_TILT);
    else if (key == GLFW_KEY_DOWN) tiltCamera(-CAMERA_TILT);
    else if (key == GLFW_KEY_LEFT)  turnCamera( CAMERA_TILT);
    else if (key == GLFW_KEY_RIGHT) turnCamera(-CAMERA_TILT);
    else if (key == GLFW_KEY_1 || key == GLFW_KEY_2 || key == GLFW_KEY_3) applyPreset(key - GLFW_KEY_0);
    else if (key == GLFW_KEY_P) { camera.projection = Projection::Perspective;  viewName = "perspectiva"; dirty = true; }
    else if (key == GLFW_KEY_O) { applyPreset(4); }
    else if (key == GLFW_KEY_Q) { applyPreset(5); }
    else if (key == GLFW_KEY_EQUAL || key == GLFW_KEY_KP_ADD)      zoomWindow(0.8f);
    else if (key == GLFW_KEY_MINUS || key == GLFW_KEY_KP_SUBTRACT) zoomWindow(1.25f);
    else if (key == GLFW_KEY_R) wantFinal = true;
}

// Anda com a câmera como num jogo, usando A, W, S, D, E e C.
// "Frente" é a direção da visada, -kc; "direita" é ic; E e C sobem e descem
// no y do MUNDO (0, 1, 0), mesmo com a câmera inclinada.
// É uma TRANSLAÇÃO da câmera: E, At e Up (que também é um ponto) andam o
// mesmo vetor, então a direção da visada e a orientação não mudam.
void App::moveCamera(int key)
{
    Camera& camera = scene.camera;
    Vector3 step;
    if (key == GLFW_KEY_W) step = -camera.kc * CAMERA_STEP;
    if (key == GLFW_KEY_S) step =  camera.kc * CAMERA_STEP;
    if (key == GLFW_KEY_A) step = -camera.ic * CAMERA_STEP;
    if (key == GLFW_KEY_D) step =  camera.ic * CAMERA_STEP;
    if (key == GLFW_KEY_E) step = Vector3(0.f,  CAMERA_STEP, 0.f);
    if (key == GLFW_KEY_C) step = Vector3(0.f, -CAMERA_STEP, 0.f);
    camera.eye = camera.eye + step;
    camera.at  = camera.at  + step;
    camera.up  = camera.up  + step;
    camera.updateBasis();
    viewName = "camera_personalizada";
    dirty = true;
}

// Inclina a câmera para cima (graus > 0) ou para baixo (graus < 0), sem sair do lugar,
// como quem acena com a cabeça. É uma ROTAÇÃO em torno do eixo que passa pelo olho E
// com a direção ic (a "direita" da câmera): um eixo arbitrário, então usamos o mesmo
// quatérnio do travesseiro azul, M = T(E) · R(q) · T(-E) (Matrix4::rotationAroundAxis).
// Giramos At e Up (os dois são PONTOS); o olho está no eixo e não se mexe.
// Pela regra da mão direita, ângulo positivo em torno de ic leva a visada (-kc) para jc: para cima.
void App::tiltCamera(float degrees)
{
    Camera& camera = scene.camera;
    Matrix4 M = Matrix4::rotationAroundAxis(camera.eye, camera.ic, degrees);
    camera.at = M.applyToPoint(camera.at);
    camera.up = M.applyToPoint(camera.up);
    camera.updateBasis();
    viewName = "camera_personalizada";
    dirty = true;
}

// Vira a câmera para a esquerda (graus > 0) ou para a direita (graus < 0), sem sair
// do lugar, como quem gira a cabeça. Rotação em torno do eixo VERTICAL do mundo,
// (0, 1, 0), que passa pelo olho E: M = T(E) · R(q) · T(-E), pelo mesmo quatérnio.
// Usamos o vertical do mundo (e não o jc) para a câmera continuar "de pé" mesmo
// inclinada. Giramos At e Up; o olho está no eixo e não se mexe.
// Pela regra da mão direita, ângulo positivo em torno de +y leva -z para -x: para a esquerda.
void App::turnCamera(float degrees)
{
    Camera& camera = scene.camera;
    Matrix4 M = Matrix4::rotationAroundAxis(camera.eye, Vector3(0.f, 1.f, 0.f), degrees);
    camera.at = M.applyToPoint(camera.at);
    camera.up = M.applyToPoint(camera.up);
    camera.updateBasis();
    viewName = "camera_personalizada";
    dirty = true;
}

// 1, 2, 3 = perspectiva com 1, 2, 3 pontos de fuga; 4 = ortográfica; 5 = oblíqua.
void App::applyPreset(int presetNumber)
{
    Camera& camera = scene.camera;
    if (presetNumber == 1) { CameraPresets::onePoint(camera);     viewName = "perspectiva_1pf"; }
    if (presetNumber == 2) { CameraPresets::twoPoint(camera);     viewName = "perspectiva_2pf"; }
    if (presetNumber == 3) { CameraPresets::threePoint(camera);   viewName = "perspectiva_3pf"; }
    if (presetNumber == 4) { CameraPresets::orthographic(camera); viewName = "ortografica"; }
    if (presetNumber == 5) { CameraPresets::oblique(camera);      viewName = "obliqua"; }
    dirty = true;
}

// factor < 1: zoom in (janela menor); factor > 1: zoom out.
void App::zoomWindow(float factor)
{
    scene.camera.zoom(factor);
    viewName += (factor < 1.f) ? "_zoom_in" : "_zoom_out";
    dirty = true;
}

// Centro da caixa envolvente do objeto selecionado: as rotações, escalas e
// cisalhamentos do painel são feitos em torno dele: T(c) · M · T(-c).
Vector3 App::selectedCenter() const
{
    AABB box = scene.objects[selected]->bounds();
    return (box.min + box.max) / 2.f;
}

// Aplica M no objeto clicado e escreve o resultado no painel (statusMessage):
//  1) Esfera, cilindro e cone só aceitam similaridades (rotação, translação,
//     espelho, escala uniforme): é a mesma regra do transform() deles
//     (ObjectTransforms.cpp). Aqui só avisamos NA TELA, em vez de só no console.
//  2) Depois de transformar, conferimos se o objeto continua no 1º octante
//     (mesmo teste do OctantCheck: o canto mínimo da caixa envolvente >= 0).
void App::applyToSelected(const Matrix4& M, const std::string& action)
{
    if (selected < 0) return;
    Object& object = *scene.objects[selected];
    bool acceptsAnyAffine = dynamic_cast<Mesh*>(&object) != nullptr
                         || dynamic_cast<Quad*>(&object) != nullptr;
    float k;
    if (!acceptsAnyAffine && !M.isSimilarity(k)) {
        statusMessage = action + " recusado: esfera, cilindro e cone so aceitam rotacao, "
                        "translacao, espelho e escala uniforme (cisalhada, a esfera vira "
                        "elipsoide e a formula de intersecao deixa de valer). Use uma malha.";
        statusIsWarning = true;
        return;
    }
    object.transform(M);
    dirty = true;
    Vector3 minimum = object.bounds().min;
    const float tolerance = -1e-5f;
    if (minimum.x < tolerance || minimum.y < tolerance || minimum.z < tolerance) {
        char text[200];
        std::snprintf(text, sizeof(text), "%s aplicado, mas o objeto SAIU do 1o octante: "
                      "min = (%.2f, %.2f, %.2f). Use \"Restaurar cena\".",
                      action.c_str(), minimum.x, minimum.y, minimum.z);
        statusMessage   = text;
        statusIsWarning = true;
    } else {
        statusMessage   = action + " aplicado.";
        statusIsWarning = false;
    }
}

// Cópia independente de um objeto, do tipo certo (malha, esfera, cilindro, cone ou quad).
// É o mesmo "make_shared<Mesh>(*peça)" que o addChair2 usa para copiar a cadeira 1.
static std::shared_ptr<Object> copyOf(const Object& object)
{
    if (const Mesh* m = dynamic_cast<const Mesh*>(&object))         return std::make_shared<Mesh>(*m);
    if (const Sphere* s = dynamic_cast<const Sphere*>(&object))     return std::make_shared<Sphere>(*s);
    if (const Cylinder* c = dynamic_cast<const Cylinder*>(&object)) return std::make_shared<Cylinder>(*c);
    if (const Cone* c = dynamic_cast<const Cone*>(&object))         return std::make_shared<Cone>(*c);
    if (const Quad* q = dynamic_cast<const Quad*>(&object))         return std::make_shared<Quad>(*q);
    return nullptr;
}

// Espelho que NÃO apaga o original: copia o objeto clicado, aplica o espelho
// só na CÓPIA e acrescenta a cópia à cena. O original continua onde estava.
// (O botão "Espelhar" transforma o próprio objeto; este cria um objeto novo.)
// O espelho é uma semelhança (det = -1), então esfera, cilindro e cone também aceitam.
void App::mirrorCopyOfSelected(const Matrix4& M)
{
    if (selected < 0) return;
    const Object& original = *scene.objects[selected];
    std::shared_ptr<Object> copy = copyOf(original);
    if (!copy) return;
    copy->name = original.name + "_espelho";
    copy->transform(M);
    scene.objects.push_back(copy);       // 'selected' continua apontando para o original
    dirty = true;
    Vector3 minimum = copy->bounds().min;
    const float tolerance = -1e-5f;
    char text[220];
    if (minimum.x < tolerance || minimum.y < tolerance || minimum.z < tolerance) {
        std::snprintf(text, sizeof(text), "Copia espelhada %s criada, mas SAIU do 1o octante: "
                      "min = (%.2f, %.2f, %.2f). Use \"Restaurar cena\".",
                      copy->name.c_str(), minimum.x, minimum.y, minimum.z);
        statusIsWarning = true;
    } else {
        std::snprintf(text, sizeof(text), "Copia espelhada %s criada; o original continua no lugar.",
                      copy->name.c_str());
        statusIsWarning = false;
    }
    statusMessage = text;
}

// Desfaz as transformações do painel: monta a cena de novo, mas mantém a
// câmera e as luzes como estão. (Apaga também as cópias espelhadas.)
void App::restoreScene()
{
    Camera camera = scene.camera;
    Color  ambient = scene.ambientLight;
    std::vector<std::shared_ptr<Light>> lights = scene.lights;
    scene = SceneBuilder::buildBedroom(assetsDir);
    scene.camera = camera;
    scene.ambientLight = ambient;
    scene.lights = lights;
    selected = -1;
    statusMessage.clear();
    dirty = true;
}

// Salva a imagem 500x500 em output/<nome>.png (renderiza antes, se a tela
// estiver com a prévia). Não sobrescreve: acrescenta _2, _3, ...
void App::savePng()
{
    if (image.width() != IMAGE_SIZE) {
        image = Framebuffer(IMAGE_SIZE, IMAGE_SIZE);
        renderer.render(scene, image);
    }
    std::filesystem::create_directories("output");
    std::string path = "output/" + viewName + ".png";
    for (int n = 2; std::filesystem::exists(path); n++) {
        path = "output/" + viewName + "_" + std::to_string(n) + ".png";
    }
    stbi_write_png(path.c_str(), IMAGE_SIZE, IMAGE_SIZE, 3, image.data(), IMAGE_SIZE * 3);
    std::cout << "Imagem salva: " << path << "\n";
}

// Os callbacks do GLFW são funções "soltas": recuperamos o App pelo user pointer.
// Se o mouse ou o teclado estiverem sobre o painel do ImGui, ignoramos.
void App::mouseButtonCallback(GLFWwindow* w, int button, int action, int)
{
    if (ImGui::GetIO().WantCaptureMouse) return;
    if (button != GLFW_MOUSE_BUTTON_LEFT || action != GLFW_PRESS) return;
    App* app = static_cast<App*>(glfwGetWindowUserPointer(w));
    double x, y;
    glfwGetCursorPos(w, &x, &y);
    app->handleClick(x, y);
}

// Segurar W, A, S, D, E, C ou as setas repete o movimento (GLFW_REPEAT);
// as outras teclas só no aperto.
void App::keyCallback(GLFWwindow* w, int key, int, int action, int mods)
{
    if (ImGui::GetIO().WantCaptureKeyboard) return;
    bool isMoveKey = (key == GLFW_KEY_W || key == GLFW_KEY_A || key == GLFW_KEY_S || key == GLFW_KEY_D
                      || key == GLFW_KEY_E || key == GLFW_KEY_C || key == GLFW_KEY_UP || key == GLFW_KEY_DOWN
                      || key == GLFW_KEY_LEFT || key == GLFW_KEY_RIGHT);
    bool repeatMove = (action == GLFW_REPEAT && isMoveKey && (mods & GLFW_MOD_CONTROL) == 0);
    if (action != GLFW_PRESS && !repeatMove) return;
    if (key == GLFW_KEY_ESCAPE) { glfwSetWindowShouldClose(w, GLFW_TRUE); return; }
    static_cast<App*>(glfwGetWindowUserPointer(w))->handleKey(key, mods);
}
