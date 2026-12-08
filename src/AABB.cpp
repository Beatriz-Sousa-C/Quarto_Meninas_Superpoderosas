// AABB.cpp  (dono: Pessoa 1)
//
// AABB = "Axis-Aligned Bounding Box" = caixa envolvente alinhada aos eixos.
// É a menor caixa com faces paralelas aos planos xy, yz e xz que contém o objeto.
//
// Para que serve no projeto:
//  (1) Acelerar a malha (aula de aceleração do ray casting): antes de testar
//      os 12 triângulos de uma caixa, testamos a AABB. Se o raio não acerta a
//      caixa, ele não pode acertar nenhum triângulo dentro dela.
//  (2) Verificar o 1º octante: se bounds().min tem x, y e z >= 0, então
//      todos os pontos do objeto também têm (o min é o menor de cada eixo).
#include "AABB.h"

// Caixa "vazia": min = +infinito e max = -infinito.
// Assim, o primeiro expand(p) faz min = max = p.
AABB::AABB()
    : min( std::numeric_limits<float>::infinity(),
           std::numeric_limits<float>::infinity(),
           std::numeric_limits<float>::infinity()),
      max(-std::numeric_limits<float>::infinity(),
          -std::numeric_limits<float>::infinity(),
          -std::numeric_limits<float>::infinity())
{
}

AABB::AABB(const Vector3& min, const Vector3& max) : min(min), max(max)
{
}

// Aumenta a caixa (se precisar) para que ela contenha o ponto p.
void AABB::expand(const Vector3& p)
{
    if (p.x < min.x) min.x = p.x;
    if (p.y < min.y) min.y = p.y;
    if (p.z < min.z) min.z = p.z;
    if (p.x > max.x) max.x = p.x;
    if (p.y > max.y) max.y = p.y;
    if (p.z > max.z) max.z = p.z;
}

// Uma "placa" (slab) é a região entre dois planos paralelos, por exemplo
// minX <= x <= maxX. A caixa é a interseção das 3 placas (x, y e z).
//
// Para um eixo: o raio P(t) = P0 + t dr entra na placa em t1 e sai em t2:
//     P0.x + t dr.x = minX  =>  t1 = (minX - P0.x) / dr.x
//     P0.x + t dr.x = maxX  =>  t2 = (maxX - P0.x) / dr.x
// Se dr.x < 0 o raio anda "para trás" em x e t1 fica maior que t2: trocamos.
//
// Raio paralelo ao eixo (dr.x = 0): em float, (número)/0 = +infinito ou
// -infinito, conforme o sinal. Se P0 está entre os planos, t1 = -inf e t2 = +inf
// (a placa não limita nada); se está fora, t1 e t2 têm o mesmo sinal infinito
// e o intervalo fica vazio. Ou seja: o teste continua certo sem caso especial.
// (Só 0/0 daria NaN; as comparações com NaN são sempre falsas, então o "if"
// abaixo simplesmente ignora esse eixo.)
static void clipBySlab(float origin, float direction, float slabMin, float slabMax,
                       float& tNear, float& tFar)
{
    float t1 = (slabMin - origin) / direction;
    float t2 = (slabMax - origin) / direction;
    if (t1 > t2) {           // garante t1 <= t2
        float temp = t1;
        t1 = t2;
        t2 = temp;
    }
    if (t1 > tNear) tNear = t1;   // tNear = maior dos t1 (último plano de entrada)
    if (t2 < tFar)  tFar  = t2;   // tFar  = menor dos t2 (primeiro plano de saída)
}

// O raio está dentro da caixa quando está dentro das 3 placas ao mesmo tempo:
// isso acontece no intervalo [tNear, tFar]. Acerta se o intervalo não é vazio
// (tNear <= tFar) e se ele cruza o intervalo pedido (tMin, tMax).
bool AABB::hitByRay(const Ray& ray, float tMin, float tMax) const
{
    float tNear = -std::numeric_limits<float>::infinity();
    float tFar  =  std::numeric_limits<float>::infinity();

    clipBySlab(ray.origin.x, ray.direction.x, min.x, max.x, tNear, tFar);
    clipBySlab(ray.origin.y, ray.direction.y, min.y, max.y, tNear, tFar);
    clipBySlab(ray.origin.z, ray.direction.z, min.z, max.z, tNear, tFar);

    return tNear <= tFar && tFar > tMin && tNear < tMax;
}
