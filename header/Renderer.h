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
