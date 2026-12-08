// Display.cpp  (dono: Pessoa 3) — o Display::show do professor virou App::drawImage.
// O OpenGL aqui só MOSTRA os pixels calculados pelo ray casting (glDrawPixels);
// não usamos iluminação, profundidade, shaders nem texturas do OpenGL.
#define GL_SILENCE_DEPRECATION
#include "App.h"
#include <GLFW/glfw3.h>

void App::drawImage()
{
    // Tamanho da janela (pontos) e do framebuffer (pixels). Em tela Retina o
    // framebuffer é maior (ex.: 2x); a razão entre os dois é a escala.
    int windowWidth, windowHeight, fbWidth, fbHeight;
    glfwGetWindowSize(window, &windowWidth, &windowHeight);
    glfwGetFramebufferSize(window, &fbWidth, &fbHeight);
    float retinaX = static_cast<float>(fbWidth)  / windowWidth;
    float retinaY = static_cast<float>(fbHeight) / windowHeight;

    glViewport(0, 0, fbWidth, fbHeight);
    glDisable(GL_DEPTH_TEST);
    glDisable(GL_LIGHTING);
    glClearColor(0.15f, 0.12f, 0.15f, 1.f);
    glClear(GL_COLOR_BUFFER_BIT);

    // Coordenadas = coordenadas da janela, com (0,0) no canto de CIMA à esquerda.
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(0.0, windowWidth, windowHeight, 0.0, -1.0, 1.0);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);

    // A imagem (500 ou 250 pixels) ocupa 500x500 da janela: ampliação = 500 / tamanho.
    // O y negativo inverte a imagem: a linha 0 do framebuffer é o topo.
    float enlarge = static_cast<float>(IMAGE_SIZE) / image.width();
    glRasterPos2i(0, 0);
    glPixelZoom(enlarge * retinaX, -enlarge * retinaY);
    glDrawPixels(image.width(), image.height(), GL_RGB, GL_UNSIGNED_BYTE, image.data());
    glPixelZoom(1.f, 1.f);
}
