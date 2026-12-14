// PhongShader.cpp  (Beatriz)
//
// Modelo de Phong (aula 3 e capítulo 6, seção 6.3), com "@" = produto
// componente a componente (R com R, G com G, B com B):
//   I = I_A @ K_a  +  soma das fontes [ I_F @ K_d f_d  +  I_F @ K_e f_s ]
//   f_d = max(0, n·l)               (difusa, lei de Lambert)
//   f_s = max(0, r·v)^m             (especular)
//   r = 2 (l·n) n - l               (reflexão de l em torno de n)
//   v = -dr                         (do ponto para o observador)
// No código: K_a = material.ka, K_d = material.kd, K_e = material.ks, m = shininess.
// Correção em relação ao esqueleto do professor: o especular só entra se n·l > 0
// (luz do lado de trás não pode gerar brilho).
#include "PhongShader.h"
#include "Texture.h"
#include <cmath>

// Cor difusa: a cor da textura em (u, v), se houver; senão o kd do material.
Color PhongShader::diffuseAt(const HitRecord& hit) const
{
    const Material& material = *hit.material;
    if (material.texture != nullptr) {
        return material.texture->sample(hit.u, hit.v);
    }
    return material.kd;
}

// Sombra: lança um raio do ponto até a luz. Se ele acertar QUALQUER objeto
// antes de chegar na luz, o ponto está na sombra dessa luz.
// A origem sai um pouco (eps) para fora da superfície, na direção da normal:
// sem isso, o raio acertaria a própria superfície por erro de arredondamento
// e apareceriam pontinhos pretos ("acne" de sombra).
// tMax = distância até a luz - eps (infinito na direcional).
// Objetos com castsShadow = false (só a luminária de teto) não bloqueiam a luz.
bool PhongShader::isInShadow(const Scene& scene, const Vector3& P, const Vector3& N,
                             const Light& light) const
{
    Ray   shadowRay(P + N * eps, light.directionToLight(P));
    float tMax = light.distanceToLight(P) - eps;
    for (const std::shared_ptr<Object>& object : scene.objects) {
        if (!object->castsShadow) continue;
        HitRecord blocker;
        if (object->intersect(shadowRay, eps, tMax, blocker)) return true;
    }
    return false;
}

// Contribuição de UMA fonte (difusa + especular), já sabendo que não há sombra.
static Color lightContribution(const Color& IF, const Color& Kd, const Material& material,
                               const Vector3& n, const Vector3& l, const Vector3& v)
{
    float fd = std::fmax(0.f, n.dot(l));                 // f_d = max(0, n·l)
    if (fd <= 0.f) return Color(0.f, 0.f, 0.f);           // luz atrás da superfície
    Vector3 r  = n * (2.f * l.dot(n)) - l;               // r = 2 (l·n) n - l
    float   fs = std::pow(std::fmax(0.f, r.dot(v)), material.shininess);   // f_s
    return IF * Kd * fd + IF * material.ks * fs;
}

Color PhongShader::shade(const Scene& scene, const Ray& ray, const HitRecord& hit) const
{
    const Material& material = *hit.material;
    Vector3 n = hit.normal;
    if (n.dot(ray.direction) > 0.f) n = -n;    // atingiu o lado de trás: vira a normal
    Vector3 v = -ray.direction;                // v = -dr

    // Com textura, a cor dela substitui K_a e K_d (ka = kd na nossa paleta).
    Color Kd = diffuseAt(hit);
    Color Ka = (material.texture != nullptr) ? Kd : material.ka;
    Color I  = scene.ambientLight * Ka;        // I_A @ K_a

    for (const std::shared_ptr<Light>& light : scene.lights) {
        if (!light->enabled) continue;
        Color IF = light->intensityAt(hit.point);           // I_F (zero fora do cone do spot)
        if (IF.r <= 0.f && IF.g <= 0.f && IF.b <= 0.f) continue;
        if (isInShadow(scene, hit.point, n, *light)) continue;
        I += lightContribution(IF, Kd, material, n, light->directionToLight(hit.point), v);
    }
    return I.clamped();
}
