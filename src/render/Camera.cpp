// Camera.cpp  (dono: Pessoa 3)
//
// Câmera da aula 12 ("Sistemas de Coordenadas") e janela da aula 02.
//   E = eye (olho), At = ponto para onde olha, Up = view-up POINT.
//   Base da câmera (ic, jc, kc) em coordenadas do mundo:
//     1) Kc = E - At            2) kc = Kc / ||Kc||        (a câmera olha para -kc)
//     3) Upv = Up - E           4) Ic = Upv x kc           5) ic = Ic / ||Ic||
//     6) jc = kc x ic
// Em coordenadas de câmera o olho está na origem e a janela no plano z = -d.
// Um ponto calculado em coordenadas de câmera vai para o mundo com M_c->w.
#include "Camera.h"
#include <cmath>
#include <iostream>

static const float PI = 3.14159265358979f;

// Câmera padrão: olho na origem olhando para -z, janela [-1,1] x [-1,1], d = 1.
Camera::Camera() : eye(0, 0, 0), at(0, 0, -1), up(0, 1, 0)
{
    updateBasis();
}

void Camera::updateBasis()
{
    kc = (eye - at).normalized();                 // passos 1 e 2
    Vector3 Upv = up - eye;                       // passo 3: Up é um ponto
    Vector3 Ic  = Upv.cross(kc);                  // passo 4
    if (Ic.length() < 1e-6f) {
        std::cerr << "Aviso: Upv paralelo a direcao de visada; a base da camera nao existe.\n";
    }
    ic = Ic.normalized();                         // passo 5
    jc = kc.cross(ic);                            // passo 6 (já unitário: kc e ic são ortonormais)
}

// M_c->w: as colunas são ic, jc, kc (para onde vão os eixos x, y, z da câmera)
// e E (para onde vai a origem da câmera).
Matrix4 Camera::cameraToWorld() const
{
    Matrix4 M;
    Vector3 columns[4] = { ic, jc, kc, eye };
    for (int col = 0; col < 4; col++) {
        M.m[0][col] = columns[col].x;
        M.m[1][col] = columns[col].y;
        M.m[2][col] = columns[col].z;
    }
    return M;
}

// M_w->c = inversa de M_c->w. Como ic, jc, kc são ortonormais, a parte 3x3 inversa
// é a transposta (linhas ic, jc, kc) e a translação vira -(ic·E), -(jc·E), -(kc·E).
Matrix4 Camera::worldToCamera() const
{
    Matrix4 M;
    Vector3 rows[3] = { ic, jc, kc };
    for (int row = 0; row < 3; row++) {
        M.m[row][0] = rows[row].x;
        M.m[row][1] = rows[row].y;
        M.m[row][2] = rows[row].z;
        M.m[row][3] = -rows[row].dot(eye);
    }
    return M;
}

// Centro do pixel (coluna c, linha l) na janela, em COORDENADAS DE CÂMERA (aula 02):
//   Δx = (xmax - xmin) / nCol      Δy = (ymax - ymin) / nLin
//   x_lc = xmin + Δx/2 + c Δx      y_lc = ymax - Δy/2 - l Δy      z_lc = -d
// (a linha 0 é o TOPO da imagem, por isso y começa em ymax e desce)
static Vector3 windowPointInCamera(const Camera& cam, int col, int row, int width, int height)
{
    float deltaX = (cam.xmax - cam.xmin) / width;
    float deltaY = (cam.ymax - cam.ymin) / height;
    float xlc = cam.xmin + deltaX / 2 + col * deltaX;
    float ylc = cam.ymax - deltaY / 2 - row * deltaY;
    return Vector3(xlc, ylc, -cam.d);
}

// O mesmo ponto em coordenadas do MUNDO: P_mundo = M_c->w · P_camera.
Vector3 Camera::pixelOnWindow(int col, int row, int width, int height) const
{
    return cameraToWorld().applyToPoint(windowPointInCamera(*this, col, row, width, height));
}

// Raio do pixel, montado em coordenadas de câmera e levado ao mundo por M_c->w
// (origem: applyToPoint; direção: applyToVector, que ignora a translação).
//   Perspectiva:  origem = olho (0,0,0);        dr = normalize((x_lc, y_lc, -d) - (0,0,0))
//   Ortográfica:  origem = (x_lc, y_lc, 0);     dr = (0, 0, -1)       (raios paralelos ao eixo)
//   Oblíqua:      origem = (x_lc, y_lc, 0);     dr = normalize(-L cosφ, -L senφ, -1)
//                 Raios paralelos, inclinados (capítulo 5, 5.1.4): o ângulo do raio com a
//                 normal da janela é arctg(L): L = 1 dá 45° (cavaleira); L = 0.5 dá arctg(1/2) (cabinet).
//                 O sinal "-" faz a profundidade aparecer na imagem subindo para a direita,
//                 no ângulo φ, como nos desenhos cavaleira e cabinet.
Ray Camera::rayForPixel(int col, int row, int width, int height) const
{
    Matrix4 M = cameraToWorld();
    Vector3 P = windowPointInCamera(*this, col, row, width, height);
    if (projection == Projection::Perspective) {
        return Ray(M.applyToPoint(Vector3(0, 0, 0)), M.applyToVector(P.normalized()));
    }
    Vector3 origin(P.x, P.y, 0.f);
    Vector3 direction(0.f, 0.f, -1.f);
    if (projection == Projection::Oblique) {
        float phi = obliqueAngleDegrees * PI / 180.f;
        direction = Vector3(-obliqueFactor * std::cos(phi), -obliqueFactor * std::sin(phi), -1.f);
    }
    return Ray(M.applyToPoint(origin), M.applyToVector(direction.normalized()));
}

// Zoom pela janela: mantém o centro e multiplica a meia-largura e a meia-altura
// por factor. factor < 1: janela menor = campo de visão menor = zoom IN.
void Camera::zoom(float factor)
{
    float centerX = (xmin + xmax) / 2, halfWidth  = (xmax - xmin) / 2 * factor;
    float centerY = (ymin + ymax) / 2, halfHeight = (ymax - ymin) / 2 * factor;
    xmin = centerX - halfWidth;   xmax = centerX + halfWidth;
    ymin = centerY - halfHeight;  ymax = centerY + halfHeight;
}
