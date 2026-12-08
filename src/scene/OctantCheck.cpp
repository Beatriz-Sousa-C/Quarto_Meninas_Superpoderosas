// OctantCheck.cpp  (dono: Pessoa 2)
// Requisito 1.2 do barema: todos os objetos no 1º octante (x, y, z >= 0).
// bounds().min é o menor x, o menor y e o menor z do objeto. Se os três forem
// >= 0, TODOS os pontos do objeto têm coordenadas >= 0.
#include "OctantCheck.h"
#include <iostream>

// Tolerância para erros de arredondamento do float (ex.: cos(90°) = -4e-8, não 0).
static const float OCTANT_TOLERANCE = -1e-5f;

bool checkFirstOctant(const Scene& scene)
{
    bool allInside = true;
    for (const std::shared_ptr<Object>& object : scene.objects) {
        Vector3 minimum = object->bounds().min;
        if (minimum.x < OCTANT_TOLERANCE || minimum.y < OCTANT_TOLERANCE
            || minimum.z < OCTANT_TOLERANCE) {
            std::cout << "Fora do 1o octante: " << object->name << "  min = ("
                      << minimum.x << ", " << minimum.y << ", " << minimum.z << ")\n";
            allInside = false;
        }
    }
    if (allInside) std::cout << "1o octante: OK (" << scene.objects.size() << " objetos)\n";
    return allInside;
}
