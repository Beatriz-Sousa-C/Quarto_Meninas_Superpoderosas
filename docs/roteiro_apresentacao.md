# Roteiro da apresentação

Antes de começar: compilar em **Release** (`cmake --build build`), rodar os três testes
(todos PASSOU) e deixar as imagens de reserva em `output/` (ver o fim do arquivo).
Abrir o app com `./build/quarto`. Atalhos: 1/2/3 presets, P/O/Q projeções, +/- zoom, W/A/S/D andar com a câmera, R render 500x500, Ctrl+S salvar.

Quem fala: **P1** = Geometria e Aparência, **P2** = Transformações e Iluminação,
**P3** = Câmera, Projeções e Interação. Qualquer um precisa saber responder qualquer parte
(ver `docs/explicacao_pessoa*.md`).

## Ordem

| # | Item do barema | Ação na interface | Quem fala |
|---|---|---|---|
| 1 | 6. Imagem ray casting 500x500 | App abre na câmera padrão; mostrar o tempo no console ("Renderizado 500x500 em ... s"). Botão **Salvar PNG** e mostrar o arquivo em `output/` | P3 |
| 2 | 1.1 Coerência temática | Falar da cena: quarto da entrada, cama tripla com as 3 cores, cabeceira com coração, criado-mudo com abajur, mesa com 2 cadeiras, janela com sol | P1 |
| 3 | 7. Criatividade e beleza | Paleta pastel (14 materiais), coração, barra da colcha, mancha de sol no piso | P1 |
| 4 | 1.2 1º octante | Console ao abrir: "1o octante: OK (57 objetos)". Explicar bounds().min >= 0 | P2 |
| 5 | 1.3.1 Esfera, cilindro, cone, malha | **Clicar** no puxador (esfera), no tapete e na mesa (cilindros), na cúpula do abajur (cone), na cama (malha). O painel mostra nome, material, ponto e t | P1 |
| 6 | 5.1 Pick | Mesmo passo: explicar que o clique usa o MESMO raio da renderização | P3 |
| 7 | 1.3.2 Quatro materiais | Painel do objeto: o campo **Material** muda a cada clique (colcha_verde_docinho, puxador_dourado...) | P1 |
| 8 | 1.3.3 Textura | **Zoom in** (botão ou `+`) sobre o piso de madeira | P1 |
| 9 | 2.1 Eye, At, Up | Painel **Camera**: mudar Eye (ex.: x de 5 para 6) e mostrar a imagem mudando; explicar Up como ponto. Atalho: W/A/S/D anda com a câmera (E, At e Up andam juntos) | P3 |
| 10 | 2.2 d e janela | Mudar d e xmin/xmax/ymin/ymax no painel | P3 |
| 11 | 3.1.1 Zoom in e zoom out | Botões **Zoom in** / **Zoom out**; depois o mesmo efeito mudando d | P3 |
| 12 | 3.1.2 1, 2 e 3 pontos de fuga | Botões **1 ponto**, **2 pontos**, **3 pontos** (ou teclas 1, 2, 3); apontar as arestas convergindo | P3 |
| 13 | 3.2 Ortográfica | Painel **Projecao**: botão **Preset ortografica** (tecla O) | P3 |
| 14 | 3.3 Oblíqua | Botão **Preset obliqua** (tecla Q); mexer em phi e L (L = 1 cavaleira, 0.5 cabinet) | P3 |
| 15 | 1.4.1 Translação | Voltar ao preset 1 ponto. Clicar num objeto; **Transladar** com t digitado | P2 |
| 16 | 1.4.2 Rotação em x, y ou z | Clicar na cadeira; **Girar (em torno do centro)** em y. Mostrar no código o rotationX(90) do disco da cabeceira | P2 |
| 17 | 1.4.2 Eixo arbitrário (quatérnio) | Mostrar o travesseiro azul; no painel, **Girar no eixo arbitrario** com ponto, direção e ângulo pedidos pelo professor | P2 |
| 18 | 1.4.3 Escala | **Escalar** um objeto (malha aceita não uniforme; esfera só uniforme) | P2 |
| 19 | 1.4.4 Cisalhamento | Mostrar os pés do criado-mudo; **Cisalhar** uma malha | P2 |
| 20 | 1.4.5 Espelho em plano arbitrário | Mostrar a cadeira 2 (espelho da 1); **Espelhar** com ponto e normal digitados. Depois **Restaurar cena** | P2 |
| 21 | 1.5.1 Pontual | Painel **Luzes**: desligar e ligar `luz_teto` | P2 |
| 22 | 1.5.2 Spot | Desligar e ligar `abajur`; mudar o **Corte (graus)** | P2 |
| 23 | 1.5.3 Direcional | Desligar `sol`: a mancha de luz no piso some (ver na câmera de 2 pontos) | P2 |
| 24 | 1.5.4 Ambiente | Mudar a cor **Ambiente** | P2 |
| 25 | 4. Sombra | Com uma luz por vez ligada, mostrar as sombras (mesa e cama na mancha de sol) | P2 |
| 26 | 5.2 Interface gráfica | Já foi usada o tempo todo; mostrar também os atalhos de teclado | P3 |

## Imagens de reserva (se a demonstração ao vivo falhar)

Salvar com o botão **Salvar PNG** (vão para `output/`): render final (1 ponto), 2 pontos, 3 pontos,
ortográfica, oblíqua, zoom in, zoom out e uma imagem com cada luz isolada (desligar as outras).

## Rodízio de explicação (ensaio)

Cada pessoa explica no quadro o módulo de OUTRA, ~10 min: P1 explica a câmera, P2 explica a
geometria, P3 explica as transformações. Quem escreveu corrige. Repetir até todos explicarem sem ler o código.
