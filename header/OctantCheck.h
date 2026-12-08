// ===== header/OctantCheck.h  (dono: Pessoa 2)
#pragma once
#include "Scene.h"

// Imprime cada objeto cuja bounds().min tenha coordenada negativa. true = tudo no 1º octante.
bool checkFirstOctant(const Scene& scene);
