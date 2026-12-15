# Pessoa 3: como explicar no quadro

Notação da aula 12: E (eye), At, Up (ponto), base da câmera ic, jc, kc. Respostas no fim do arquivo.

---

## 1. Base da câmera (src/render/Camera.cpp, updateBasis)

1) Kc = E − At   2) kc = Kc/||Kc||   3) Upv = Up − E   4) Ic = Upv × kc   5) ic = Ic/||Ic||   6) jc = kc × ic
- A câmera olha para **−kc** (kc aponta do alvo para o olho).
- **Up é um PONTO**: o vetor "para cima" é Upv = Up − E. Se usássemos Up como vetor com o olho fora
  da origem, a câmera ficaria torta.
- ic sai do produto vetorial, então é perpendicular a kc e a Upv; jc = kc × ic fecha a base ortonormal
  (é a "parte de Upv perpendicular a kc").
- Se Upv for paralelo a kc, Ic = 0 e não existe base (o código avisa no console).

**Teste.** E (5,5,10), At (5,5,0), Up (5,6,10): kc = (0,0,1), ic = (1,0,0), jc = (0,1,0).
**Perguntas.** (1) Por que a câmera olha para −kc? (2) O que dá errado se Up for tratado como vetor?

---

## 2. Matrizes de mudança de sistema de coordenadas (aula 12)

- **M_c->w** = colunas [ic jc kc E] (última linha 0 0 0 1): leva um ponto da câmera para o mundo.
  Ex.: (1,0,0) da câmera vira E + ic.
- **M_w->c** = linhas [ic; jc; kc] e última coluna −(ic·E), −(jc·E), −(kc·E): é a inversa. Como a
  base é ortonormal, a inversa da parte 3x3 é a transposta.
- O professor leva a cena para a câmera (M_w->c). Nós levamos o raio da câmera para o mundo (M_c->w):
  é a mesma relação, só que sem transformar os 59 objetos a cada imagem.

**Teste.** M_w->c · M_c->w = identidade; M_w->c leva E para (0,0,0).
**Perguntas.** (1) Por que a inversa de M_c->w é tão fácil? (2) Para onde M_c->w leva a origem da câmera?

---

## 3. Pixel → ponto da janela → raio (aula 02)

Em coordenadas de câmera (olho na origem, janela em z = −d):
Δx = (xmax − xmin)/nCol, Δy = (ymax − ymin)/nLin
x_lc = xmin + Δx/2 + c·Δx,  y_lc = ymax − Δy/2 − l·Δy,  z_lc = −d
(o "+Δx/2" pega o CENTRO do pixel; a linha 0 é o topo, por isso y começa em ymax e desce).

| Projeção | Origem (câmera) | Direção (câmera) |
|---|---|---|
| Perspectiva | (0, 0, 0) | normalize(x_lc, y_lc, −d) |
| Ortográfica | (x_lc, y_lc, 0) | (0, 0, −1) |
| Oblíqua | (x_lc, y_lc, 0) | normalize(−L cosφ, −L senφ, −1) |

Depois: origem com applyToPoint de M_c->w, direção com applyToVector (vetor: a translação não age).
- **Ortográfica**: raios paralelos e perpendiculares à janela; a janela está em unidades do MUNDO (±2.9).
- **Cuidado da ortográfica e da oblíqua**: cada raio NASCE no seu ponto da janela, então a janela inteira
  tem de estar DENTRO do quarto. Por isso o olho fica em y = 2.9 e a meia-altura é 2.9: a janela vai de
  y = 0 (piso) a y = 5.8 (teto). Se passasse disso, os raios de baixo nasceriam sob o piso (céu na imagem)
  e os de cima acima do teto (face de fora do teto na imagem).
- **Oblíqua**: raios paralelos, mas inclinados. O ângulo com a normal da janela é arctg(L):
  L = 1 dá 45° (**cavaleira**), L = 0.5 dá arctg(1/2) (**cabinet**). φ é a direção em que a
  profundidade aparece na imagem.
- **Preset da oblíqua** (cabinet, φ = 45°, L = 0.5): olho E = (5, 2.9, 8.3), janela com centro (0.8, 0) e
  meia-largura 2.9. O olho vem para mais perto (z = 8.3) porque o deslocamento L·profundidade·(cos φ, sen φ)
  diminui com a profundidade; assim cabem o coração, a cama, a mesa, uma cadeira e o tapete.

**Testes.** Imagem 1x1, perspectiva: dr = (0,0,−1). Ortográfica: todos os raios com dr = −kc e origens diferentes.
**Perguntas.** (1) Por que somar Δx/2? (2) Qual a diferença de origem entre perspectiva e ortográfica?

---

## 4. Zoom

- **Pela janela**: zoom(f) mantém o centro e multiplica meia-largura e meia-altura por f. f < 1: janela
  menor → campo de visão menor → **zoom in**.
- **Por d**: na perspectiva o raio é (x_lc, y_lc, −d); só importa a razão (tamanho da janela)/d.
  Aumentar d é o mesmo que diminuir a janela (o teste mostra: d = 2 com ±0.6 dá os mesmos raios que d = 1 com ±0.3).
- Na ortográfica, d não muda nada (raios paralelos): o zoom é só pela janela.

**Perguntas.** (1) Por que aumentar d dá zoom in? (2) E na ortográfica, mudar d faz algo?

---

## 5. Pontos de fuga (presets, capítulo 5)

Arestas **paralelas ao plano da janela** continuam paralelas na imagem; as outras convergem para um ponto de fuga.
- **1 ponto** (E (5,3,9.5), At (5,3,0)): visada paralela a z. Arestas em x e y paralelas à janela; só as em z convergem.
- **2 pontos** (E (9.2,3,9.3), At (3.5,3,2.5)): visada horizontal e girada. Verticais continuam paralelas; x e z convergem.
- **3 pontos** (E (9.2,5.3,9.3), At (3.5,0.5,2.5)): visada inclinada para baixo e girada. Nenhuma direção é paralela à janela: x, y e z convergem.

**Pergunta.** Por que o preset de 2 pontos mantém At com o mesmo y do olho?

---

## 6. Renderer e pick (src/render/Renderer.cpp)

- **closestHit** (do professor): cada objeto só aceita t menor que o mais próximo até agora.
- **render**: para cada pixel, rayForPixel → closestHit → Phong (ou cor do céu); imprime o tempo.
- **pick**: o MESMO rayForPixel do pixel clicado; o HitRecord diz qual objeto (ponteiro), e procuramos
  o índice dele na lista. O clique vem em coordenadas da janela (não do framebuffer, que no Retina é 2x).

**Pergunta.** Por que o pick precisa usar o mesmo raio da renderização?

---

## 7. App (src/app/)

- Janela GLFW 850x500, contexto OpenGL **legado** (sem core profile: o glDrawPixels precisa dele no Mac).
- O OpenGL só mostra os pixels (glDrawPixels); toda a imagem vem do nosso ray casting.
- Só renderiza quando algo muda: prévia 250x250 ampliada; botão/tecla R para 500x500; Salvar PNG em `output/`.
- Cliques sobre o painel são ignorados (ImGui::GetIO().WantCaptureMouse).
- **W/A/S/D**: andam com a câmera somando o mesmo vetor a E, At e Up (os três são PONTOS):
  W = −kc·passo (frente, a câmera olha para −kc), S = +kc·passo, A = −ic·passo, D = +ic·passo.
  Como os três andam juntos, Kc = E − At e Upv = Up − E não mudam: é uma translação da câmera.
  Pergunta: por que o Up também precisa andar? (Resposta: Up é um ponto; se ficasse parado,
  Upv = Up − E mudaria e a câmera giraria.)

---

## Respostas

1. (1) kc = E − At aponta do alvo para o olho; a visada é o contrário. (2) Com o olho fora da origem, Up como vetor não é a direção "para cima" relativa ao olho e a imagem gira.
2. (1) ic, jc, kc são ortonormais: a inversa da parte 3x3 é a transposta. (2) Para E (a 4ª coluna).
3. (1) Para o raio passar pelo centro do pixel, não pelo canto. (2) Perspectiva: todos do olho; ortográfica: cada um do seu ponto da janela.
4. (1) A mesma janela mais longe do olho cobre um ângulo menor. (2) Não: os raios são paralelos e a origem não depende de d.
5. Para a visada ser horizontal: as arestas verticais ficam paralelas à janela e não convergem.
6. Para o objeto escolhido ser exatamente o que aparece naquele pixel.
