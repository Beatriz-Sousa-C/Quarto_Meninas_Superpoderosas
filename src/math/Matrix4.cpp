// Matrix4.cpp  (dono: Pessoa 2)
//
// Matriz 4x4 em coordenadas homogêneas (capítulo 4, seções 4.7 e 4.8).
// m[linha][coluna]; o ponto é um vetor COLUNA e p' = M p.
// Ponto:  (x, y, z, 1) -> a última coluna (translação) é somada.
// Vetor:  (x, y, z, 0) -> a translação é multiplicada por 0 e some.
// Composição: (A * B) p = A (B p), então B age PRIMEIRO.
//   Ex.: T * R * S escala, depois gira, depois translada.
#include "Matrix4.h"
#include "Quaternion.h"
#include <cmath>

static const float PI = 3.14159265358979f;

static float toRadians(float degrees)
{
    return degrees * PI / 180.f;
}

// Identidade: m[i][j] = 1 se i == j, senão 0.
Matrix4::Matrix4()
{
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            m[i][j] = (i == j) ? 1.f : 0.f;
}

// Produto de matrizes: C[i][j] = soma em k de A[i][k] B[k][j].
Matrix4 Matrix4::operator*(const Matrix4& B) const
{
    Matrix4 C;
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            C.m[i][j] = 0.f;
            for (int k = 0; k < 4; k++)
                C.m[i][j] += m[i][k] * B.m[k][j];
        }
    }
    return C;
}

// p' = M (x, y, z, 1). A última linha das nossas matrizes é sempre (0 0 0 1),
// então a 4ª coordenada continua 1 e não precisa dividir.
Vector3 Matrix4::applyToPoint(const Vector3& p) const
{
    return Vector3(m[0][0]*p.x + m[0][1]*p.y + m[0][2]*p.z + m[0][3],
                   m[1][0]*p.x + m[1][1]*p.y + m[1][2]*p.z + m[1][3],
                   m[2][0]*p.x + m[2][1]*p.y + m[2][2]*p.z + m[2][3]);
}

// v' = M (x, y, z, 0): a coluna da translação é ignorada.
Vector3 Matrix4::applyToVector(const Vector3& v) const
{
    return Vector3(m[0][0]*v.x + m[0][1]*v.y + m[0][2]*v.z,
                   m[1][0]*v.x + m[1][1]*v.y + m[1][2]*v.z,
                   m[2][0]*v.x + m[2][1]*v.y + m[2][2]*v.z);
}

// Determinante da parte 3x3 (regra de Sarrus / cofatores da 1ª linha).
// det < 0: a transformação espelha e inverte a orientação dos triângulos.
float Matrix4::determinant3x3() const
{
    return m[0][0] * (m[1][1]*m[2][2] - m[1][2]*m[2][1])
         - m[0][1] * (m[1][0]*m[2][2] - m[1][2]*m[2][0])
         + m[0][2] * (m[1][0]*m[2][1] - m[1][1]*m[2][0]);
}

// Matriz de transformação dos vetores normais (texto do professor
// "Matriz de Transformação dos Vetores Normais"):
//   - tangente v vira v' = M v; a normal precisa continuar perpendicular: (n')^T v' = 0;
//   - com n' = A n: n^T A^T M v = 0 para todo v com n^T v = 0  =>  A^T M = I
//     =>  A = (M^-1)^T;
//   - em coordenadas homogêneas, só o bloco 3x3 entra; a última linha e a
//     última coluna são as da identidade (a translação não mexe em normais).
// Conta da inversa 3x3: M^-1 = adj(M) / det(M), e adj(M) = C^T, onde C é a matriz
// dos cofatores. Logo (M^-1)^T = C / det(M): basta a matriz dos cofatores!
//   Cofator C[i][j] = (-1)^(i+j) · (determinante 2x2 sem a linha i e a coluna j).
//   Ex.: C[0][0] = m11 m22 - m12 m21;  C[0][1] = -(m10 m22 - m12 m20).
// Com índices "circulares" (i+1 e i+2 módulo 3) o sinal (-1)^(i+j) já sai certo.
Matrix4 Matrix4::normalMatrix() const
{
    float det = determinant3x3();
    Matrix4 N;                                    // identidade: fecha a 4ª linha e coluna
    for (int i = 0; i < 3; i++) {
        int i1 = (i + 1) % 3, i2 = (i + 2) % 3;  // as duas outras linhas
        for (int j = 0; j < 3; j++) {
            int j1 = (j + 1) % 3, j2 = (j + 2) % 3;   // as duas outras colunas
            float cofactor = m[i1][j1] * m[i2][j2] - m[i1][j2] * m[i2][j1];
            N.m[i][j] = cofactor / det;           // (M^-1)^T = C / det
        }
    }
    return N;
}

// Similaridade = rotação, translação, espelho e escala UNIFORME.
// Na parte 3x3, as colunas são as imagens de i, j e k. Numa similaridade elas
// têm o mesmo comprimento k (o fator de escala) e são ortogonais entre si.
// Tolerância relativa de 1e-4 (erros de arredondamento do float).
bool Matrix4::isSimilarity(float& uniformScale) const
{
    Vector3 c0(m[0][0], m[1][0], m[2][0]);   // imagem de i
    Vector3 c1(m[0][1], m[1][1], m[2][1]);   // imagem de j
    Vector3 c2(m[0][2], m[1][2], m[2][2]);   // imagem de k
    float k = c0.length();
    uniformScale = k;
    if (k < 1e-8f) return false;
    float tolLength = 1e-4f * k;             // para comparar comprimentos
    float tolDot    = 1e-4f * k * k;         // para os produtos escalares
    bool sameLength = std::fabs(c1.length() - k) < tolLength && std::fabs(c2.length() - k) < tolLength;
    bool orthogonal = std::fabs(c0.dot(c1)) < tolDot && std::fabs(c0.dot(c2)) < tolDot
                   && std::fabs(c1.dot(c2)) < tolDot;
    return sameLength && orthogonal;
}

// T(tx, ty, tz): identidade com a translação na última coluna.
Matrix4 Matrix4::translation(float tx, float ty, float tz)
{
    Matrix4 T;
    T.m[0][3] = tx;
    T.m[1][3] = ty;
    T.m[2][3] = tz;
    return T;
}

// S(sx, sy, sz): (x', y', z') = (sx x, sy y, sz z), em relação à origem.
Matrix4 Matrix4::scale(float sx, float sy, float sz)
{
    Matrix4 S;
    S.m[0][0] = sx;
    S.m[1][1] = sy;
    S.m[2][2] = sz;
    return S;
}

// Rotações em torno dos eixos (θ > 0: anti-horário pela regra da mão direita).
//   Rx = [1 0 0; 0 c -s; 0 s c]
Matrix4 Matrix4::rotationX(float degrees)
{
    float c = std::cos(toRadians(degrees)), s = std::sin(toRadians(degrees));
    Matrix4 R;
    R.m[1][1] = c;  R.m[1][2] = -s;
    R.m[2][1] = s;  R.m[2][2] =  c;
    return R;
}

//   Ry = [c 0 s; 0 1 0; -s 0 c]   (permutação cíclica x -> y -> z -> x)
Matrix4 Matrix4::rotationY(float degrees)
{
    float c = std::cos(toRadians(degrees)), s = std::sin(toRadians(degrees));
    Matrix4 R;
    R.m[0][0] =  c;  R.m[0][2] = s;
    R.m[2][0] = -s;  R.m[2][2] = c;
    return R;
}

//   Rz = [c -s 0; s c 0; 0 0 1]
Matrix4 Matrix4::rotationZ(float degrees)
{
    float c = std::cos(toRadians(degrees)), s = std::sin(toRadians(degrees));
    Matrix4 R;
    R.m[0][0] = c;  R.m[0][1] = -s;
    R.m[1][0] = s;  R.m[1][1] =  c;
    return R;
}

// Rotação em torno de um eixo arbitrário que passa por P, por quatérnio.
// O quatérnio só gira em torno de eixos que passam pela ORIGEM, então:
//   1º T(-P) leva o eixo para a origem; 2º R(q) gira; 3º T(P) devolve.
//   M = T(P) · R(q) · T(-P)   (a da direita age primeiro)
Matrix4 Matrix4::rotationAroundAxis(const Vector3& pointOnAxis,
                                    const Vector3& axisDirection, float degrees)
{
    Matrix4 R = Quaternion::fromAxisAngle(axisDirection, degrees).toMatrix();
    return translation(pointOnAxis.x, pointOnAxis.y, pointOnAxis.z) * R
         * translation(-pointOnAxis.x, -pointOnAxis.y, -pointOnAxis.z);
}

// Cisalhamento (capítulo 4, 4.7.4). Ex.: "plano xy na direção x":
//   x' = x + tg(γ) y = x + shxy y. Aqui o parâmetro xy é esse shxy = tg(γ).
//   x' = x + xy y + xz z ;  y' = yx x + y + yz z ;  z' = zx x + zy y + z
Matrix4 Matrix4::shear(float xy, float xz, float yx, float yz, float zx, float zy)
{
    Matrix4 Sh;
    Sh.m[0][1] = xy;  Sh.m[0][2] = xz;
    Sh.m[1][0] = yx;  Sh.m[1][2] = yz;
    Sh.m[2][0] = zx;  Sh.m[2][1] = zy;
    return Sh;
}

// Espelho em relação ao plano que passa por P0 com normal n (capítulo 4, 4.7.5).
// Para o plano pela origem: P' = P - 2 (P·n) n  =>  Sn = I - 2 n n^T,
// isto é, tira-se do ponto DUAS vezes a componente na direção da normal.
// Para o plano por P0: M = T(P0) · Sn · T(-P0).  det(Sn) = -1.
Matrix4 Matrix4::mirror(const Vector3& pointOnPlane, const Vector3& planeNormal)
{
    Vector3 n = planeNormal.normalized();
    float   nv[3] = { n.x, n.y, n.z };
    Matrix4 Sn;
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            Sn.m[i][j] = ((i == j) ? 1.f : 0.f) - 2.f * nv[i] * nv[j];   // δij - 2 ni nj
    const Vector3& P0 = pointOnPlane;
    return translation(P0.x, P0.y, P0.z) * Sn * translation(-P0.x, -P0.y, -P0.z);
}
