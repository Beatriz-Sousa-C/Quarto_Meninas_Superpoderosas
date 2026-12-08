# Pessoa 1: como explicar no quadro

Notação da aula: raio P(t) = P0 + t·dr, com dr unitário (então t é a distância).
"·" é produto escalar e "×" é produto vetorial. Normal sempre unitária e apontando para FORA.
Respostas das perguntas no fim do arquivo.

---

## 1. Esfera (src/objects/Sphere.cpp)

**Ideia.** P está na esfera se ||P − C|| = R. Troca P por P0 + t·dr e eleva ao quadrado.

**Conta.** Com oc = P0 − C:
(dr·dr) t^2 + 2(oc·dr) t + (oc·oc − R^2) = 0.
O professor usa hb = b/2 = oc·dr, então t = (−hb ± sqrt(hb^2 − a·c)) / a.

- disc < 0: o raio não toca a esfera.
- A menor raiz é a entrada. Se ela for menor que tMin (o raio nasceu dentro da esfera), testa a maior, que é a saída.
- Normal: n = (P − C)/R (já é unitária, porque ||P − C|| = R).

**Teste.** C = (5,5,5), R = 1, P0 = (5,5,0), dr = (0,0,1): t = 4, n = (0,0,−1).

**Perguntas.** (1) Por que dividir por R basta para normalizar? (2) Em que situação a segunda raiz é a resposta?

---

## 2. Caixa envolvente AABB (src/AABB.cpp)

**Ideia.** A caixa é a interseção de 3 "placas" (faixa entre dois planos paralelos), uma por eixo.

**Conta, eixo x.** t1 = (minX − P0.x)/dr.x e t2 = (maxX − P0.x)/dr.x; troca se t1 > t2.
tNear = maior dos t1 dos 3 eixos (o raio só está dentro depois de entrar em todas as placas).
tFar = menor dos t2 (sai quando sai da primeira).
Acerta se tNear <= tFar, tFar > tMin e tNear < tMax.

**dr.x = 0.** Em float, número/0 dá ±infinito. Se P0.x está entre os planos, sai [−inf, +inf] e o eixo não limita nada. Se está fora, os dois infinitos têm o mesmo sinal e o intervalo fica vazio. Não precisa de "if" especial.

**Para que serve.** (a) Acelera a malha: se o raio não acerta a caixa, pula os 12 triângulos. (b) Verifica o 1º octante: se bounds().min >= 0 em x, y e z, o objeto inteiro está no 1º octante.

**Teste.** Caixa (0,0,0)–(1,1,1), raio P0 = (2,2,2), dr = (1,0,0): não acerta.

**Perguntas.** (1) Por que tNear é o MAIOR dos t1? (2) Por que min >= 0 garante que todos os pontos estão no 1º octante?

---

## 3. Malha de triângulos (src/objects/Mesh.cpp)

**Estrutura (aula 08-11).** Três listas: vértices (x, y, z), arestas (vértice inicial, vértice final) e faces (aresta 1, aresta 2, aresta 3).
As arestas de cada face estão em sequência anti-horária vista de fora. Para achar os vértices da face (texto "Validação...", item 1.1):
V1 = vértice comum às arestas 1 e 2; V2 = a outra ponta da aresta 2; V3 = a outra ponta da aresta 1.
O professor acha o vértice comum com produtos dos ids (n1 = id11·id12; n = n1/id21), o que supõe ids a partir de 1; como nossos índices começam em 0, o código compara os índices direto.
O cubo unitário tem 8 vértices, 18 arestas (12 do cubo + 6 diagonais) e 12 faces.

**Triângulo P1, P2, P3 (método do professor).**
1. r1 = P2 − P1, r2 = P3 − P1, N = r1 × r2, n = N/||N||. ||N|| = 2·At (o dobro da área).
2. Plano: (P − P1)·n = 0, logo tI = −((P0 − P1)·n) / (dr·n). Se dr·n é quase 0, o raio é paralelo ao plano.
3. PI = P0 + tI·dr e v = PI − P1 = c1·r1 + c2·r2. Base dual:
   c1 = v·(r2 × n)/2At, c2 = v·(n × r1)/2At, c3 = 1 − (c1 + c2).
   PI está dentro se c1, c2 e c3 forem todos >= 0. (Cada c é uma razão de áreas: subtriângulo / triângulo.)

**Laço.** Testa a AABB e depois cada face, guardando o menor t (o "closest" diminui a cada acerto).

**Outras funções.** recomputeNormalsAndBounds recalcula n = (B − A) × (C − A) normalizado e refaz a caixa.
flipFaces troca a aresta 1 com a aresta 2: (V1, V2, V3) vira (V1, V3, V2). Depois de um espelho (det < 0) a ordem fica horária e a normal apontaria para dentro; o flip conserta.
unitBox é o cubo [0,1]^3 com 12 triângulos. boxAt escala e translada o cubo.

**Testes.** boxAt((2,2,2),(1,1,1)), P0 = (2.5,2.5,0), dr = (0,0,1): t = 2, n = (0,0,−1). Na unitBox, toda normal aponta para fora.
Exemplo da aula: P1 = (0,0,0), P2 = (6,0,0), P3 = (0,3,0). PI = (2,1,0) dá c1 = c2 = c3 = 1/3 (dentro); P' = (6,3,0) dá c3 = −1 (fora).

**Perguntas.** (1) Por que trocar a aresta 1 com a aresta 2 inverte a normal? (2) O que significa c3 < 0 geometricamente?

---

## 4. Cilindro (src/objects/Cylinder.cpp), aula 6

**Dados.** Cb (centro da base), dc (eixo unitário), R, H. Topo: Ct = Cb + H·dc.

**Lateral.** M = I − dc·dc^T tira de um vetor a parte na direção do eixo: M·x = x − (x·dc)·dc.
Para P, o vetor do eixo até P é BP = M·w, com w = P − Cb. P está na lateral se ||M·w||^2 = R^2.
Trocando P = P0 + t·dr (agora w = P0 − Cb):
a = (M·dr)·(M·dr), b = 2(M·w)·(M·dr), c = (M·w)·(M·w) − R^2.
Projetar no plano perpendicular ao eixo transforma o cilindro num círculo 2D: é a "esfera" em 2D.

**Validade.** 0 <= (P − Cb)·dc <= H. Se a menor raiz falhar, testa a maior.
**Normal da lateral.** n = M·(P − Cb)/R.
**Tampas.** Plano: t = (C − P0)·n/(dr·n), mais ||P − C|| <= R. Base: normal −dc; topo: normal +dc.
**a ≈ 0.** O raio é paralelo ao eixo: só as tampas podem ser atingidas.

**Testes.** Cb = (5,0,5), dc = (0,1,0), H = 2, R = 1. P0 = (5,1,0), dr = (0,0,1): t = 4, n = (0,0,−1). P0 = (5,5,5), dr = (0,−1,0): tampa de cima, t = 3, n = (0,1,0).

**Perguntas.** (1) Por que (M·dr)·(M·dr) = dr^T·M·dr? (Dica: M·M = M e M^T = M.) (2) Por que testar só a menor raiz perde o raio que entra pela tampa e sai pela lateral?

---

## 5. Cone (src/objects/Cone.cpp)

**Dados.** Cb, dc (da base para o vértice), R, H. Vértice V = Cb + H·dc. cos^2θ = H^2/(H^2 + R^2).

**Lateral.** P está no cone se (P − V) faz o ângulo θ com o eixo: ((P − V)·dc)^2 = cos^2θ·||P − V||^2.
Com w = P0 − V e dr·dr = 1:
a = (dr·dc)^2 − cos^2θ, b = 2[(dr·dc)(w·dc) − cos^2θ·(dr·w)], c = (w·dc)^2 − cos^2θ·(w·w).

**Por que cos^2.** Evita a raiz, mas o quadrado aceita os dois lados do vértice: a equação é de um cone DUPLO.
O teste 0 <= (P − Cb)·dc <= H joga fora a folha de cima (acima de V) e o que está abaixo da base.

**Normal.** radial = parte de (P − Cb) perpendicular ao eixo, normalizada; n = normalize(radial·H + dc·R).
Ela é perpendicular à geratriz, que tem direção (−radial·R + dc·H).

**Base opcional.** hasBase = false na cúpula do abajur, para a luz spot sair por baixo.

**Teste.** Cb = (5,0,5), dc = (0,1,0), H = 2, R = 1, P0 = (5,1,0), dr = (0,0,1): t = 4.5, n = (0, 0.447, −0.894).

**Perguntas.** (1) Sem o teste de altura, onde mais o raio poderia "acertar"? (2) Por que a cúpula precisa ficar sem base?

---

## 6. Quad, o piso (src/objects/Quad.cpp)

**Dados.** P = C + s·eU + t·eV, com 0 <= s, t <= 1. N = eU × eV.
**Plano.** t = (C − P0)·N/(dr·N).
**Coordenadas.** De P − C = s·eU + t·eV:
"× eV" dos dois lados: (P − C) × eV = s·N, logo s = ((P − C) × eV)·N / (N·N).
"eU ×" dos dois lados: eU × (P − C) = t·N, logo t = (eU × (P − C))·N / (N·N).
Dentro se s e t estão em [0,1]. hit.u = s, hit.v = t.
**Lado da normal.** Depende da ordem: no piso, (0,0,10) × (10,0,0) = (0,100,0), para cima.

**Teste.** Piso, P0 = (2,5,3), dr = (0,−1,0): t = 5, u = 0.3 (z/10), v = 0.2 (x/10), n = (0,1,0).

**Perguntas.** (1) Se trocar eU com eV, o que acontece com a normal? (2) Por que u = 0.3 nesse teste?

---

## 7. Textura (src/Texture.cpp), aula 11

**Ideia.** A imagem tem m × m pixels; (u, v) em [0,1] escolhem um pixel.
Repetição: fx = u·tilesU − floor(u·tilesU) (fica com a parte fracionária).
Coluna c = fx·largura; linha l = (1 − fy)·altura, porque a linha 0 da imagem é o TOPO e v cresce para cima.
kd = (r, g, b)/255. Vizinho mais próximo: pega o pixel inteiro, sem misturar vizinhos.

**Caminho do (u, v).** Quad preenche hit.u, hit.v; o PhongShader (Pessoa 2) chama texture->sample(u, v) e usa a cor no lugar de ka e kd.

**Teste.** Com tilesU = 4, sample(0.05) = sample(0.30), porque 0.30 = 0.05 + 1/4.

**Perguntas.** (1) O que acontece na imagem se esquecer o (1 − fy)? (2) Para que serve o "min(..., largura − 1)"?

---

## 8 e 9. Paleta e móveis

- 14 materiais com ka = kd e ks baixo (0.02 a 0.1 nos tecidos), para o aspecto de maquete. Só o metal e o puxador brilham (0.3 a 0.4).
- Disco da cabeceira: nasce na origem com eixo y, rotationX(90) leva o eixo para z, translation(5, 1.8, 0.2) coloca no lugar.
- Coração: T(c)·Rz(45)·T(−c) gira o quadrado em torno do próprio centro (a matriz da direita age primeiro).
- Folgas de 0.005 a 0.01 entre superfícies que se tocam (colcha, tapete, coração) evitam manchas de superfícies coplanares.

**Perguntas.** (1) Por que T(c)·Rz·T(−c) e não só Rz? (2) Por que o tapete fica em y = 0.01 e não em y = 0?

---

## Respostas

1. (1) ||P − C|| = R. (2) Quando o raio começa dentro da esfera, a entrada fica atrás (t < tMin) e o acerto é a saída.
2. (1) O raio só está dentro da caixa depois de ter entrado em TODAS as placas. (2) min é o menor valor de cada coordenada entre todos os pontos.
3. (1) (V1, V2, V3) vira (V1, V3, V2): r1 e r2 trocam de lugar e N = r1 × r2 troca de sinal (r2 × r1 = −r1 × r2). (2) PI está do lado de fora da aresta oposta a P1.
4. (1) dr^T·M^T·M·dr = dr^T·M·dr, porque M^T = M e M·M = M. (2) A entrada é pela tampa; a menor raiz da lateral pode cair fora da altura e a maior ser a saída.
5. (1) Na folha de cima do cone duplo, acima do vértice. (2) A base fechada bloquearia a luz spot que fica dentro da cúpula.
6. (1) N troca de sinal (o piso ficaria com normal para baixo). (2) u anda em z: 3/10 = 0.3.
7. (1) A textura fica de cabeça para baixo. (2) Com u = 1 exato, fx·largura daria uma coluna fora da imagem.
8. (1) Rz sozinho gira em torno da origem e o quadrado iria parar em outro lugar. (2) Em y = 0, a base do tapete e o piso brigam no mesmo plano e aparecem manchas.
