// AppPanels.cpp  (Lara) — painéis do Dear ImGui.
// Cada controle que muda a cena marca dirty = true (renderiza a prévia de novo).
#include "App.h"
#include <memory>
#include "imgui.h"
#include "SpotLight.h"

// Edita um Vector3 com 3 caixas de número; devolve true se mudou.
static bool editVector(const char* label, Vector3& v)
{
    float values[3] = { v.x, v.y, v.z };
    if (!ImGui::InputFloat3(label, values, "%.2f")) return false;
    v = Vector3(values[0], values[1], values[2]);
    return true;
}

// Edita uma Color com o seletor de cor do ImGui; devolve true se mudou.
static bool editColor(const char* label, Color& c)
{
    float values[3] = { c.r, c.g, c.b };
    if (!ImGui::ColorEdit3(label, values)) return false;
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

// Liga/desliga e intensidade de cada luz; corte do spot; luz ambiente.
void App::drawLightsPanel()
{
    if (editColor("Ambiente", scene.ambientLight)) dirty = true;
    for (size_t i = 0; i < scene.lights.size(); i++) {
        Light& light = *scene.lights[i];
        ImGui::PushID(static_cast<int>(i));
        if (ImGui::Checkbox(light.name.c_str(), &light.enabled)) dirty = true;
        if (editColor("Intensidade", light.intensity)) dirty = true;
        std::shared_ptr<SpotLight> spot = std::dynamic_pointer_cast<SpotLight>(scene.lights[i]);
        if (spot && ImGui::SliderFloat("Corte (graus)", &spot->cutoffDegrees, 5.f, 89.f)) dirty = true;
        ImGui::PopID();
    }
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
    if (ImGui::Button("Espelhar"))
        applyToSelected(Matrix4::mirror(Vector3(mirrorPoint[0], mirrorPoint[1], mirrorPoint[2]),
                                        Vector3(mirrorNormal[0], mirrorNormal[1], mirrorNormal[2])),
                        "Espelho");
}
