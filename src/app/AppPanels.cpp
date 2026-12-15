// AppPanels.cpp  (Lara) — painéis do Dear ImGui.
// Cada controle que muda a cena marca dirty = true (renderiza a prévia de novo).
#include "App.h"
#include <memory>
#include "imgui.h"
#include "PointLight.h"
#include "SpotLight.h"
#include "DirectionalLight.h"

// Edita um Vector3 com 3 caixas de número; devolve true se mudou.
static bool editVector(const char* label, Vector3& v)
{
    float values[3] = { v.x, v.y, v.z };
    if (!ImGui::InputFloat3(label, values, "%.2f")) return false;
    v = Vector3(values[0], values[1], values[2]);
    return true;
}

// Edita uma Color com o seletor de cor do ImGui; devolve true se mudou.
// ImGuiColorEditFlags_Float: mostra R, G, B de 0 a 1 (como no código e nas aulas),
// e não de 0 a 255, que é o padrão do ImGui.
static bool editColor(const char* label, Color& c)
{
    float values[3] = { c.r, c.g, c.b };
    if (!ImGui::ColorEdit3(label, values, ImGuiColorEditFlags_Float)) return false;
    c = Color(values[0], values[1], values[2]);
    return true;
}

// Painel fixo à direita da imagem, com seções que abrem e fecham.
void App::drawPanel()
{
    ImGui::SetNextWindowPos(ImVec2(static_cast<float>(IMAGE_SIZE), 0.f));
    ImGui::SetNextWindowSize(ImVec2(static_cast<float>(PANEL_WIDTH), static_cast<float>(IMAGE_SIZE)));
    ImGui::Begin("Controles", nullptr, ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoResize
                                        | ImGuiWindowFlags_NoCollapse);
    if (ImGui::Button("Renderizar 500x500")) wantFinal = true;
    ImGui::SameLine();
    if (ImGui::Button("Salvar PNG")) savePng();
    ImGui::Text("Imagem atual: %dx%d", image.width(), image.height());
    if (ImGui::CollapsingHeader("Camera", ImGuiTreeNodeFlags_DefaultOpen)) drawCameraPanel();
    if (ImGui::CollapsingHeader("Projecao")) drawProjectionPanel();
    if (ImGui::CollapsingHeader("Luzes")) drawLightsPanel();
    if (openSelection) {                      // acabou de clicar: abre o painel do objeto
        ImGui::SetNextItemOpen(true);
        openSelection = false;
    }
    if (ImGui::CollapsingHeader("Objeto selecionado (clique na imagem)")) drawSelectionPanel();
    ImGui::End();
}

// Eye, At, Up (ponto), d, janela, presets e zoom.
void App::drawCameraPanel()
{
    Camera& camera = scene.camera;
    bool changed = editVector("Eye", camera.eye);
    changed |= editVector("At", camera.at);
    changed |= editVector("Up (ponto)", camera.up);
    changed |= ImGui::InputFloat("d", &camera.d, 0.1f, 0.5f, "%.2f");
    changed |= ImGui::InputFloat("xmin", &camera.xmin, 0.1f, 0.5f, "%.2f");
    changed |= ImGui::InputFloat("xmax", &camera.xmax, 0.1f, 0.5f, "%.2f");
    changed |= ImGui::InputFloat("ymin", &camera.ymin, 0.1f, 0.5f, "%.2f");
    changed |= ImGui::InputFloat("ymax", &camera.ymax, 0.1f, 0.5f, "%.2f");
    if (changed) {
        camera.updateBasis();
        viewName = "camera_personalizada";
        dirty = true;
    }
    if (ImGui::Button("1 ponto")) applyPreset(1);
    ImGui::SameLine();
    if (ImGui::Button("2 pontos")) applyPreset(2);
    ImGui::SameLine();
    if (ImGui::Button("3 pontos")) applyPreset(3);
    if (ImGui::Button("Zoom in")) zoomWindow(0.8f);
    ImGui::SameLine();
    if (ImGui::Button("Zoom out")) zoomWindow(1.25f);
    ImGui::TextDisabled("W/S: frente/tras   A/D: lados");
    ImGui::TextDisabled("E/C: sobe/desce");
    ImGui::TextDisabled("setas cima/baixo: inclina   esq/dir: vira");
}

// Perspectiva, ortográfica ou oblíqua; φ e L da oblíqua.
void App::drawProjectionPanel()
{
    Camera& camera = scene.camera;
    int current = static_cast<int>(camera.projection);
    bool changed = ImGui::RadioButton("Perspectiva", &current, 0);
    ImGui::SameLine();
    changed |= ImGui::RadioButton("Ortografica", &current, 1);
    ImGui::SameLine();
    changed |= ImGui::RadioButton("Obliqua", &current, 2);
    if (changed) {
        camera.projection = static_cast<Projection>(current);
        const char* names[3] = { "perspectiva", "ortografica", "obliqua" };
        viewName = names[current];
        dirty = true;
    }
    if (ImGui::SliderFloat("phi (graus)", &camera.obliqueAngleDegrees, 0.f, 90.f)) dirty = true;
    if (ImGui::SliderFloat("L", &camera.obliqueFactor, 0.f, 1.f)) dirty = true;
    ImGui::TextWrapped("L = 1: cavaleira; L = 0.5: cabinet. Na ortografica e na obliqua a "
                       "janela esta em unidades do mundo: use os presets abaixo.");
    if (ImGui::Button("Preset ortografica")) applyPreset(4);
    ImGui::SameLine();
    if (ImGui::Button("Preset obliqua")) applyPreset(5);
}

// Edita uma DIREÇÃO: depois de digitada, é normalizada (as luzes guardam direções
// unitárias). Um vetor nulo não é direção: nesse caso o valor antigo fica.
static bool editDirection(const char* label, Vector3& d)
{
    Vector3 typed = d;
    if (!editVector(label, typed)) return false;
    if (typed.length() < 1e-6f) return false;
    d = typed.normalized();
    return true;
}

// Por luz: liga/desliga, intensidade e, conforme o tipo,
//   pontual    -> posição;
//   spot       -> posição, direção (para onde aponta) e corte;
//   direcional -> direção em que a luz VIAJA (não tem posição: está "no infinito").
// Luz ambiente: só a cor.
void App::drawLightsPanel()
{
    if (editColor("Ambiente", scene.ambientLight)) dirty = true;
    for (size_t i = 0; i < scene.lights.size(); i++) {
        Light& light = *scene.lights[i];
        ImGui::PushID(static_cast<int>(i));
        ImGui::Separator();
        if (ImGui::Checkbox(light.name.c_str(), &light.enabled)) dirty = true;
        if (editColor("Intensidade", light.intensity)) dirty = true;
        std::shared_ptr<PointLight>       point = std::dynamic_pointer_cast<PointLight>(scene.lights[i]);
        std::shared_ptr<SpotLight>        spot  = std::dynamic_pointer_cast<SpotLight>(scene.lights[i]);
        std::shared_ptr<DirectionalLight> sun   = std::dynamic_pointer_cast<DirectionalLight>(scene.lights[i]);
        if (point && editVector("Posicao", point->position)) dirty = true;
        if (spot) {
            if (editVector("Posicao", spot->position)) dirty = true;
            if (editDirection("Aponta para", spot->direction)) dirty = true;
            if (ImGui::SliderFloat("Corte (graus)", &spot->cutoffDegrees, 5.f, 89.f)) dirty = true;
        }
        if (sun && editDirection("Direcao (viaja)", sun->direction)) dirty = true;
        ImGui::PopID();
    }
}

// Cor e brilho do objeto clicado. Cada objeto tem a PRÓPRIA cópia do material,
// então só ele muda (os outros do mesmo material ficam como estavam).
// Convenção da paleta: ka = kd, então a cor muda as duas.
// Com textura (o piso), a cor da imagem substitui kd e ka: o campo não tem efeito.
void App::drawMaterialEditor()
{
    Material& material = scene.objects[selected]->material;
    if (material.texture != nullptr) {
        ImGui::TextDisabled("Objeto com textura: a cor vem da imagem.");
        return;
    }
    if (editColor("Cor (kd = ka)", material.kd)) {
        material.ka = material.kd;
        dirty = true;
    }
    float ks = material.ks.r;                     // a paleta usa o mesmo ks em R, G e B
    if (ImGui::SliderFloat("Brilho ks", &ks, 0.f, 1.f)) {
        material.ks = Color(ks, ks, ks);
        dirty = true;
    }
    if (ImGui::SliderFloat("Expoente m", &material.shininess, 1.f, 128.f)) dirty = true;
}

// Dados do pick e as transformações sobre o objeto clicado.
void App::drawSelectionPanel()
{
    if (selected < 0) {
        ImGui::TextWrapped("Clique em um objeto da imagem.");
        if (ImGui::Button("Restaurar cena")) restoreScene();
        return;
    }
    ImGui::Text("Nome: %s", scene.objects[selected]->name.c_str());
    ImGui::Text("Material: %s", pickHit.material->name.c_str());
    ImGui::Text("Ponto: (%.2f, %.2f, %.2f)", pickHit.point.x, pickHit.point.y, pickHit.point.z);
    ImGui::Text("t = %.3f", pickHit.t);
    drawMaterialEditor();
    ImGui::Separator();
    drawRigidTransforms();
    drawShapeTransforms();
    drawStatus();
    if (ImGui::Button("Restaurar cena")) restoreScene();
}

// Resultado da última transformação: vermelho = recusada ou fora do 1º octante; verde = ok.
void App::drawStatus()
{
    if (statusMessage.empty()) return;
    ImVec4 color = statusIsWarning ? ImVec4(1.f, 0.45f, 0.45f, 1.f) : ImVec4(0.5f, 0.9f, 0.5f, 1.f);
    ImGui::PushStyleColor(ImGuiCol_Text, color);
    ImGui::TextWrapped("%s", statusMessage.c_str());
    ImGui::PopStyleColor();
}

// Translação; rotação em x, y ou z em torno do centro do objeto; eixo arbitrário (quatérnio).
void App::drawRigidTransforms()
{
    Vector3 c = selectedCenter();
    Matrix4 toOrigin = Matrix4::translation(-c.x, -c.y, -c.z), back = Matrix4::translation(c.x, c.y, c.z);
    ImGui::InputFloat3("t", translateBy, "%.2f");
    if (ImGui::Button("Transladar"))
        applyToSelected(Matrix4::translation(translateBy[0], translateBy[1], translateBy[2]), "Translacao");
    ImGui::Combo("eixo", &rotationAxis, "x\0y\0z\0");
    ImGui::InputFloat("graus", &rotationDeg, 5.f, 15.f, "%.1f");
    if (ImGui::Button("Girar (em torno do centro)")) {
        Matrix4 R = (rotationAxis == 0) ? Matrix4::rotationX(rotationDeg)
                  : (rotationAxis == 1) ? Matrix4::rotationY(rotationDeg) : Matrix4::rotationZ(rotationDeg);
        applyToSelected(back * R * toOrigin, "Rotacao");
    }
    ImGui::InputFloat3("ponto do eixo", axisPoint, "%.2f");     // começa no centro do objeto
    ImGui::InputFloat3("direcao do eixo", axisDir, "%.2f");
    ImGui::InputFloat("graus (eixo)", &axisDeg, 5.f, 15.f, "%.1f");
    if (ImGui::Button("Girar no eixo arbitrario (quaternio)"))
        applyToSelected(Matrix4::rotationAroundAxis(Vector3(axisPoint[0], axisPoint[1], axisPoint[2]),
                                                    Vector3(axisDir[0], axisDir[1], axisDir[2]), axisDeg),
                        "Rotacao no eixo arbitrario");
}

// Escala e cisalhamento em torno do centro; espelho em plano dado por ponto e normal.
// (Esfera, cilindro e cone recusam escala não uniforme e cisalhamento: o aviso aparece no painel.)
void App::drawShapeTransforms()
{
    Vector3 c = selectedCenter();
    Matrix4 toOrigin = Matrix4::translation(-c.x, -c.y, -c.z), back = Matrix4::translation(c.x, c.y, c.z);
    ImGui::InputFloat3("s", scaleBy, "%.2f");
    if (ImGui::Button("Escalar"))
        applyToSelected(back * Matrix4::scale(scaleBy[0], scaleBy[1], scaleBy[2]) * toOrigin, "Escala");
    ImGui::InputFloat3("xy xz yx", shearBy, "%.2f");
    ImGui::InputFloat3("yz zx zy", shearBy + 3, "%.2f");
    if (ImGui::Button("Cisalhar"))
        applyToSelected(back * Matrix4::shear(shearBy[0], shearBy[1], shearBy[2],
                                              shearBy[3], shearBy[4], shearBy[5]) * toOrigin,
                        "Cisalhamento");
    ImGui::InputFloat3("ponto do plano", mirrorPoint, "%.2f");   // começa no centro do objeto
    ImGui::InputFloat3("normal do plano", mirrorNormal, "%.2f");
    Matrix4 mirrorMatrix = Matrix4::mirror(Vector3(mirrorPoint[0], mirrorPoint[1], mirrorPoint[2]),
                                           Vector3(mirrorNormal[0], mirrorNormal[1], mirrorNormal[2]));
    if (ImGui::Button("Espelhar"))                    // espelha o próprio objeto
        applyToSelected(mirrorMatrix, "Espelho");
    ImGui::SameLine();
    if (ImGui::Button("Espelhar copia"))              // cria uma cópia espelhada; o original fica
        mirrorCopyOfSelected(mirrorMatrix);
}
