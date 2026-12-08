// Renderer.cpp  (dono: Pessoa 3)
// Laço do ray casting: para cada pixel, um raio; o objeto mais próximo atingido
// é sombreado pelo Phong (Pessoa 2); se nada for atingido, cor de fundo (céu).
#include "Renderer.h"
#include <chrono>
#include <iostream>
#include <limits>

// Interseção mais próxima (do esqueleto do professor): cada objeto só aceita
// t menor que o "closest" atual, então no fim fica o mais perto do olho.
bool Renderer::closestHit(const Scene& scene, const Ray& ray, HitRecord& hit) const
{
    bool  found   = false;
    float closest = std::numeric_limits<float>::infinity();
    for (const std::shared_ptr<Object>& object : scene.objects) {
        HitRecord candidate;
        if (object->intersect(ray, eps, closest, candidate)) {
            found   = true;
            closest = candidate.t;
            hit     = candidate;
        }
    }
    return found;
}

// Para cada pixel (linha l, coluna c): raio -> objeto mais próximo -> cor.
void Renderer::render(const Scene& scene, Framebuffer& fb) const
{
    std::chrono::steady_clock::time_point start = std::chrono::steady_clock::now();
    for (int row = 0; row < fb.height(); row++) {
        for (int col = 0; col < fb.width(); col++) {
            Ray ray = scene.camera.rayForPixel(col, row, fb.width(), fb.height());
            HitRecord hit;
            Color color = closestHit(scene, ray, hit) ? shader.shade(scene, ray, hit)
                                                      : scene.background;
            fb.setPixel(col, row, color);
        }
    }
    std::chrono::duration<double> seconds = std::chrono::steady_clock::now() - start;
    std::cout << "Renderizado " << fb.width() << "x" << fb.height() << " em "
              << seconds.count() << " s\n";
}

// Pick: usa EXATAMENTE o mesmo raio da renderização para o pixel clicado.
// O HitRecord diz qual objeto foi atingido (ponteiro); procuramos esse
// ponteiro na lista da cena para devolver o índice.
int Renderer::pick(const Scene& scene, int col, int row, int width, int height, HitRecord& hit) const
{
    Ray ray = scene.camera.rayForPixel(col, row, width, height);
    if (!closestHit(scene, ray, hit)) return -1;
    for (int i = 0; i < static_cast<int>(scene.objects.size()); i++) {
        if (scene.objects[i].get() == hit.object) return i;
    }
    return -1;
}
