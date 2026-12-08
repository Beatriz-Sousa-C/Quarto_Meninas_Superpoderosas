// SceneLights.cpp  (dono: Pessoa 2) — as quatro luzes (tabela 4.3 do plano).
#include "SceneBuilder.h"
#include "PointLight.h"
#include "SpotLight.h"
#include "DirectionalLight.h"

void SceneBuilder::addLights(Scene& scene)
{
    // Ambiente: evita sombras completamente pretas.
    scene.ambientLight = Color(0.25f, 0.22f, 0.24f);

    // Pontual: logo ABAIXO da esfera da luminária (centro y = 5.45, raio 0.35);
    // dentro dela, a própria esfera bloquearia a luz.
    scene.lights.push_back(std::make_shared<PointLight>("luz_teto",
        Vector3(5.f, 4.95f, 5.f), Color(0.45f, 0.42f, 0.40f)));

    // Spot: dentro da cúpula do abajur, acima da haste, apontando para baixo.
    // A cúpula não tem base, então a luz sai por baixo e ilumina o criado-mudo.
    scene.lights.push_back(std::make_shared<SpotLight>("abajur",
        Vector3(7.8f, 1.95f, 0.8f), Vector3(0.f, -1.f, 0.f), 50.f, 2.f, Color(0.60f, 0.50f, 0.35f)));

    // Direcional (sol): viaja para +x (entra pela janela da parede esquerda),
    // desce e vai um pouco para o fundo. Desenha a mancha no piso em x 2.7–5.8, z 2.8–6.8.
    scene.lights.push_back(std::make_shared<DirectionalLight>("sol",
        Vector3(1.f, -0.8f, -0.3f), Color(0.65f, 0.60f, 0.50f)));
}
