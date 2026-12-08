# Pessoa 2: como explicar no quadro

Notação: ponto p = (x, y, z, 1) e vetor v = (x, y, z, 0) em coordenadas homogêneas; p' = M p.
Ângulos em graus nas funções, radianos só dentro delas. Respostas das perguntas no fim do arquivo.

---

## 1. Matriz 4x4 e coordenadas homogêneas (src/math/Matrix4.cpp)

**Por que 4x4.** Uma matriz 3x3 só faz transformações lineares (que mantêm a origem). Translação não é
linear: p' = p + t. Com a 4ª coordenada, a translação vira a última coluna:
T = [1 0 0 tx; 0 1 0 ty; 0 0 1 tz; 0 0 0 1].
- Ponto (w = 1): a última coluna é somada, então o ponto anda.
- Vetor (w = 0): a última coluna é multiplicada por 0, então direções (eixos, normais) não andam.

**Composição.** (A · B) p = A (B p): a matriz da DIREITA age primeiro. T · R · S escala, depois gira, depois translada.

**Escala.** S = diag(sx, sy, sz, 1), em relação à origem. É uniforme se sx = sy = sz.

**Teste.** translation(1,2,3): o ponto (0,0,0) vira (1,2,3) e o vetor (0,0,1) não muda.

**Perguntas.** (1) Por que a translação não afeta o eixo do cilindro? (2) Em T · S, qual age primeiro?

---

## 2. Rotações em x, y e z

Rx = [1 0 0; 0 c −s; 0 s c], Ry = [c 0 s; 0 1 0; −s 0 c], Rz = [c −s 0; s c 0; 0 0 1], com c = cos θ e s = sen θ.
θ > 0 é anti-horário olhando do lado positivo do eixo (regra da mão direita). Ry vem de Rx pela permutação
cíclica x → y → z → x. Inversa: R(−θ) = R^T (matriz ortonormal).

**Na cena.** Disco da cabeceira: rotationX(90) leva o eixo (0,1,0) para (0, cos 90, sen 90) = (0,0,1).

**Perguntas.** (1) Por que a inversa de uma rotação é a transposta? (2) Para onde rotationZ(90) leva (1,0,0)?

---

## 3. Quatérnio e eixo arbitrário (src/math/Quaternion.cpp)

**Notação do professor.** q = (v, w): parte vetorial v e parte escalar w. Conjugado q* = (−v, w).
**Produto ⋄ (eq. 11).** qL ⋄ qR = (vL × vR + wL vR + vL wR, −vL·vR + wL wR). Sai de distribuir o produto
com i⋄j = k, j⋄k = i, k⋄i = j e i⋄i = j⋄j = k⋄k = −1.
**Rotação (eq. 18).** O vetor vira qe = (p, 0) e qs = q ⋄ qe ⋄ q*. O texto mostra que, com
q = (sen θ u, cos θ), o resultado gira 2θ. Por isso, para girar θ, usamos **θ/2**: q = (sen(θ/2) u, cos(θ/2)).
**Matriz (eq. 27).** É o produto QL · QR das matrizes de q e de q*. Primeira linha:
[vx^2 − vy^2 − vz^2 + w^2, 2vx vy − 2vz w, 2vx vz + 2vy w]. O termo (4,4) é ||q||^2 = 1, por isso a
mesma matriz serve para pontos e vetores.
**Eixo que não passa pela origem.** O quatérnio só gira em torno de eixos pela origem:
M = T(P) · R(q) · T(−P) leva o eixo para a origem, gira e devolve.
**Eixo normalizado.** Se u não for unitário, q não é unitário e a matriz deforma o objeto.

**Testes.** fromAxisAngle((0,1,0), 90).rotate(1,0,0) = (0,0,−1). rotationAroundAxis((1,0,0),(0,0,1),180) leva (2,0,0) a (0,0,0).
**Na cena.** Travesseiro azul: eixo normalize(1, 0.4, 0) pela aresta de trás e de baixo, −25°.

**Perguntas.** (1) Por que o quatérnio usa θ/2? (2) Por que precisamos de T(P) e T(−P)?

---

## 4. Cisalhamento

Capítulo 4: "plano xy na direção x": x' = x + tg(γ) y = x + shxy y (y e z não mudam). A função recebe
os 6 fatores: x' = x + xy y + xz z; y' = yx x + y + yz z; z' = zx x + zy y + z.
**Na cena.** Pés do criado-mudo, em torno do topo de cada pé: M = T(topo) · Sh · T(−topo). Embaixo,
y − ytopo = −0.5, então x anda −0.5·xy: com xy = −0.3 (lado +x), a ponta vai 0.15 para fora.

**Teste.** shear(xy = 0.5): (0,2,0) vira (1,2,0).
**Perguntas.** (1) Por que cisalhar em torno do topo, e não da origem? (2) O cisalhamento é uma similaridade?

---

## 5. Espelho em plano arbitrário

Plano pela origem com normal unitária n: P' = P − 2 (P·n) n (tira duas vezes a componente normal:
a primeira leva ao plano, a segunda atravessa). Em matriz: Sn = I − 2 n n^T, ou (δij − 2 ni nj).
Plano por P0: M = T(P0) · Sn · T(−P0). det(Sn) = −1.
**Por que det < 0 importa.** O espelho inverte a orientação: a volta anti-horária das arestas vira horária
e a normal n = r1 × r2 apontaria para DENTRO. O Mesh::transform chama flipFaces() para consertar.
**Na cena.** Cadeira 2 = cópia da cadeira 1 + mirror((2.8,0,6.2), (1,0,1)). Centro (1.6,·,6.2) → (2.8,·,7.4).

**Testes.** mirror((2,0,0),(1,0,0)): (3,1,1) vira (1,1,1) e det = −1.
**Perguntas.** (1) Por que "duas vezes" a componente normal? (2) O que aconteceria com a cadeira 2 sem flipFaces?

---

## 6. Transformar cada tipo de objeto (src/math/ObjectTransforms.cpp)

- **Malha**: cada vértice com applyToPoint; cada normal com a matriz das normais do professor,
  n' = (M^-1)^T n (normalizada); se det < 0, flipFaces; depois refaz a caixa.
  **Por que (M^-1)^T.** Um vetor tangente v vira M v. A normal nova precisa continuar perpendicular:
  (A n)^T (M v) = n^T A^T M v = 0 sempre que n^T v = 0. Basta A^T M = I, ou seja, A = (M^-1)^T.
  Em rotação pura, (R^-1)^T = R; no cisalhamento e na escala não uniforme, aplicar M direto na normal dá errado.
  **Conta.** (M^-1)^T = C / det(M), onde C é a matriz dos cofatores (C[0][0] = m11 m22 − m12 m21 etc.).
- **Quad**: canto como ponto, arestas como vetores.
- **Esfera, cilindro, cone**: só similaridade (colunas da parte 3x3 com o mesmo comprimento k e
  ortogonais). Centro/base viram ponto; (eixo · H) vira vetor: comprimento = nova altura, direção = novo eixo; raio × k.
  Com cisalhamento ou escala não uniforme, a esfera viraria elipsoide e a fórmula não vale mais: a função
  recusa e escreve "transformação não suportada em <nome>: use malha".

**Perguntas.** (1) Por que a escala não uniforme funciona na malha e não na esfera? (2) Por que não dá para aplicar M direto na normal num cisalhamento?

---

## 7. Luzes (src/lights/)

- **Ambiente** (I_A): cor constante da cena, somada como I_A @ K_a. Evita preto total nas sombras.
- **Pontual**: l = (P_F − P)/||P_F − P||; distância = ||P_F − P||; intensidade constante.
- **Spot**: igual à pontual, mais o cone: cos φ = (−l)·s (s = direção do spot). Se cos φ < cos(corte), I = 0;
  senão I = I_F (cos φ)^e (capítulo 6, 6.2.4).
- **Direcional** (sol): só direção. l = −direção (a luz VIAJA na direção; l aponta para a luz); distância infinita.

**Testes.** Spot em (0,5,0) para baixo, corte 30°: cheio em (0,0,0) e zero em (5,0,0) (φ = 45°).
**Perguntas.** (1) Por que a distância da direcional é infinita? (2) Se o sinal da direção do sol estiver trocado, o que acontece?

---

## 8. Phong e sombra (src/lights/PhongShader.cpp)

I = I_A @ K_a + soma das luzes ligadas e não bloqueadas de [ I_F @ K_d f_d + I_F @ K_e f_s ]
- f_d = max(0, n·l) (Lambert); f_s = max(0, r·v)^m; r = 2 (l·n) n − l; v = −dr.
- Se n·dr > 0 (atingiu o lado de trás), vira a normal.
- Textura: a cor dela substitui K_a e K_d.
- Correção do esqueleto: o especular só entra se n·l > 0.
- No fim, clamp (cada canal entre 0 e 1).

**Sombra.** Raio de P + n·eps na direção l, até tMax = distância − eps. Se acertar qualquer objeto, a luz
não conta. O eps evita a "acne" (o raio acertar a própria superfície por arredondamento).

**Perguntas.** (1) O que é a acne de sombra? (2) Por que o especular não pode entrar com n·l <= 0?

---

## 9. 1º octante (src/scene/OctantCheck.cpp)

bounds().min tem o menor x, o menor y e o menor z do objeto. Se os três são >= 0, todos os pontos são.
Tolerância −1e-5 porque cos(90°) em float dá −4e-8.

---

## Respostas

1. (1) O eixo é vetor (w = 0): a coluna da translação é multiplicada por 0. (2) S.
2. (1) R é ortonormal: R^T R = I, logo R^-1 = R^T. (2) Para (0,1,0).
3. (1) q ⋄ p ⋄ q* gira 2θ (texto do professor, seção 8). (2) O quatérnio só gira em torno de eixos pela origem.
4. (1) Para o topo ficar preso no corpo (T(topo) leva o topo para a origem, onde o cisalhamento não mexe). (2) Não: as colunas deixam de ser ortogonais.
5. (1) Uma vez chega ao plano; duas atravessa até o simétrico. (2) As normais apontariam para dentro e a cadeira ficaria escura.
6. (1) Cada vértice transformado continua num triângulo plano; a esfera transformada vira elipsoide, que a fórmula não cobre. (2) Porque M n deixa de ser perpendicular à superfície cisalhada; só (M^-1)^T n continua (ex.: shear xy = 0.5 leva (0,1,0) para (0.5,1,0) com M, mas a face de cima continua com normal (0,1,0)).
7. (1) O sol está "no infinito"; qualquer objeto no caminho faz sombra. (2) O sol ilumina o lado de fora da parede e nada entra pela janela.
8. (1) Pontinhos pretos causados pelo raio de sombra batendo na própria superfície. (2) A luz está atrás da superfície; ela não pode refletir brilho para o observador.
