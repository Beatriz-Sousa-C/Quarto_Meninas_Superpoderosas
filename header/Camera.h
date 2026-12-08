// ===== header/Camera.h  (dono: Pessoa 3)
#pragma once
#include "Ray.h"

enum class Projection { Perspective, Orthographic, Oblique };

class Camera {
public:
    Vector3 eye, at, up;                        // up é um PONTO (view-up point): vup = up - eye
    float   d = 1.f;                            // distância focal (janela no plano z = -d)
    float   xmin = -1.f, xmax = 1.f, ymin = -1.f, ymax = 1.f;  // janela em coord. de câmera
    Projection projection       = Projection::Perspective;
    float   obliqueAngleDegrees = 45.f;         // ângulo φ da projeção oblíqua
    float   obliqueFactor       = 0.5f;         // 1.0 = cavaleira, 0.5 = cabinet
    Vector3 u, v, w;                            // base da câmera (calculada)

    Camera();
    void    updateBasis();                      // chamar sempre que eye/at/up mudarem
    Vector3 pixelOnWindow(int col, int row, int width, int height) const; // centro do pixel, no MUNDO
    Ray     rayForPixel  (int col, int row, int width, int height) const;
    void    zoom(float factor);                 // factor < 1: zoom in (janela menor)
};
