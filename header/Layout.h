// ===== header/Layout.h  (compartilhado; escrito na Etapa 0) — planta da cena
#pragma once
#include "Vector3.h"

namespace Layout {
    // Quarto: x de 0 a 10, y de 0 a 6, z de 0 a 10. Paredes com 0.2 de espessura, PARA DENTRO.
    constexpr float ROOM_X = 10.f, ROOM_Y = 6.f, ROOM_Z = 10.f, WALL = 0.2f;
    // Janela vazada na parede esquerda (x de 0 a 0.2)
    constexpr float WINDOW_Z0 = 4.5f, WINDOW_Z1 = 7.5f, WINDOW_Y0 = 2.0f, WINDOW_Y1 = 4.5f;
    // Porta na parede da frente (z de 9.8 a 10)
    constexpr float DOOR_X0 = 3.5f, DOOR_X1 = 6.5f, DOOR_Y1 = 4.5f;
    // Centros de referência dos móveis (y = 0 é o piso)
    const Vector3 BED_CENTER       {5.0f, 0.f, 2.3f};
    const Vector3 NIGHTSTAND_CENTER{7.8f, 0.f, 0.8f};
    const Vector3 TABLE_CENTER     {2.8f, 0.f, 6.2f};
    const Vector3 RUG_CENTER       {6.0f, 0.f, 6.0f};
    const Vector3 CEILING_LAMP     {5.0f, 5.45f, 5.0f};  // esfera r = 0.35 encostada no teto
}
