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
