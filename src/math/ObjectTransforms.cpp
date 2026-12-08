// ObjectTransforms.cpp  (dono: Pessoa 2)
//
// Todas as implementações de transform() ficam aqui, num lugar só.
// Estratégia da equipe: transformar o OBJETO (os dados dele), não o raio.
//
//   Objeto            Aceita                                  Por quê
//   Malha             qualquer afim (inclusive cisalhamento,  transformar cada vértice preserva
//                     escala não uniforme e espelho)          a malha
//   Quad (piso)       qualquer afim                           paralelogramo continua paralelogramo
//   Esfera, cilindro, só similaridades (rotação, translação,  cisalhada, a esfera vira elipsoide
//   cone              espelho, escala uniforme)               e a fórmula de interseção deixa de valer
//
// Pontos (centro, base, vértices, canto) usam applyToPoint (w = 1);
// direções (eixo, arestas do quad) usam applyToVector (w = 0, a translação não age).
#include <iostream>
#include "Matrix4.h"
#include "Sphere.h"
#include "Cylinder.h"
#include "Cone.h"
#include "Quad.h"
#include "Mesh.h"

// Verifica se M é similaridade. Se não for, avisa no console e o objeto não muda.
static bool acceptsOnlySimilarity(const Matrix4& M, const std::string& name, float& k)
{
    if (M.isSimilarity(k)) return true;
    std::cout << "transformacao nao suportada em " << name << ": use malha\n";
    return false;
}

// Esfera: o centro é um ponto; o raio é multiplicado pelo fator de escala k.
void Sphere::transform(const Matrix4& M)
{
    float k;
    if (!acceptsOnlySimilarity(M, name, k)) return;
    center = M.applyToPoint(center);
    radius = radius * k;
}

// Cilindro: a base é um ponto. O vetor (eixo · H), da base ao topo, é transformado
// como VETOR: o comprimento dele é a nova altura e a direção é o novo eixo.
void Cylinder::transform(const Matrix4& M)
{
    float k;
    if (!acceptsOnlySimilarity(M, name, k)) return;
    Vector3 baseToTop = M.applyToVector(axis * height);
    baseCenter = M.applyToPoint(baseCenter);
    height     = baseToTop.length();
    axis       = baseToTop.normalized();
    radius     = radius * k;
}

// Cone: igual ao cilindro (base ponto, eixo · H vetor, raio × k).
void Cone::transform(const Matrix4& M)
{
    float k;
    if (!acceptsOnlySimilarity(M, name, k)) return;
    Vector3 baseToApex = M.applyToVector(axis * height);
    baseCenter = M.applyToPoint(baseCenter);
    height     = baseToApex.length();
    axis       = baseToApex.normalized();
    radius     = radius * k;
}

// Quad: o canto é ponto e as arestas são vetores. A normal (eU x eV) é
// recalculada no intersect, então ela acompanha qualquer afim.
void Quad::transform(const Matrix4& M)
{
    corner = M.applyToPoint(corner);
    edgeU  = M.applyToVector(edgeU);
    edgeV  = M.applyToVector(edgeV);
}

// Malha: cada vértice é um ponto. Depois:
//  - se det < 0 (espelho), a ordem das arestas das faces fica horária: flipFaces()
//    a deixa anti-horária de novo;
//  - as normais são RECALCULADAS a partir dos vértices novos (n = r1 x r2).
//    Isso dá a mesma direção que aplicar (M^-1)^T na normal antiga (texto do
//    professor "Matriz de Transformação dos Vetores Normais"), sem precisar
//    calcular a inversa. Por isso cisalhamento e escala não uniforme funcionam.
void Mesh::transform(const Matrix4& M)
{
    for (Vector3& p : vertices) {
        p = M.applyToPoint(p);
    }
    if (M.determinant3x3() < 0.f) {
        flipFaces();
    }
    recomputeNormalsAndBounds();
}
