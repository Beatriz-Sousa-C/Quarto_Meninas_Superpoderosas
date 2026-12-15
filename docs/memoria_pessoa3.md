# Memória da Pessoa 3 (Câmera, Projeções e Interação)

Arquivo de continuidade: o que foi feito, por quê, o que falta e o que lembrar.
Se abrir uma conversa nova com a IA, mande este arquivo junto (e os das Pessoas 1 e 2).

## REGRAS DA DONA DO TRABALHO (valem para todas as pessoas)

- **Não remover NADA do projeto sem permissão explícita dela.**
- Prioridade: ficar **fiel ao que o professor explica**, mesmo que isso mude o contrato.
- Desenvolvimento em branches; **sem PR para a `main` até ela pedir**.

## Estado atual (08/12/2026)

- Branch: `p3-camera`, criada a partir da `p2-transformacoes` (tem o código das 3 pessoas).
- **O projeto completo compila com o CMake da raiz** e o app `quarto` abre e funciona
  (testado num monitor virtual, com cliques e teclas simulados; capturas em `docs/previa_p3_app.png`).
- `test_camera`: **10/10 PASSOU** (6 de aceitação + 4 extras). `test_geometry` 17/17 e `test_transforms` 28/28
  também passam pelo CMake principal.
- Render 500x500 da cena: ~0.7–1.2 s em Release (impresso no console).

| Etapa | Arquivo | Situação |
|---|---|---|
| 0 Fundação | CMakeLists.txt, README.md, third_party/ | pronto. Headers e arquivos do professor já existiam (Pessoa 1). Não havia legado para remover (Janela, SceneLoader etc. nunca entraram no repositório) |
| 1 Base da câmera | src/render/Camera.cpp | pronto, notação da aula 12 (ic, jc, kc) |
| 2 pixelOnWindow | src/render/Camera.cpp | pronto: ponto em coordenadas de câmera (aula 02) levado ao mundo por M_c->w |
| 3 rayForPixel | src/render/Camera.cpp | pronto: perspectiva, ortográfica e oblíqua |
| 4 zoom | src/render/Camera.cpp + painel | pronto (janela e d) |
| 5 Renderer | src/render/Renderer.cpp | pronto (closestHit do professor, render com tempo, pick) |
| 6 SceneBuilder | src/scene/SceneBuilder.cpp | pronto, na ordem do plano |
| 7 Presets | src/scene/CameraPresets.cpp/.h | pronto (ortográfica e oblíqua com janela ajustada, ver decisões) |
| 8 App | src/app/App.h, App.cpp, Display.cpp, AppPanels.cpp | pronto (850x500, prévia 250, final 500, salvar PNG) |
| 9 Pick | src/app/App.cpp | pronto (ignora cliques no painel; painel do objeto abre sozinho) |
| 10 Painéis | src/app/AppPanels.cpp | pronto (câmera, projeção, luzes com corte do spot, objeto + transformações) |
| 11 Roteiro | docs/roteiro_apresentacao.md | pronto |
| 12 Testes | tests/test_camera.cpp | pronto |

## Como compilar

Ver `README.md` (macOS, Windows, Linux). Resumo: `cmake -S . -B build -DCMAKE_BUILD_TYPE=Release`,
`cmake --build build`, `./build/quarto`. Versões: GLFW 3.5.1 e Dear ImGui v1.93.1 (as estáveis mais recentes em 08/12/2026).
Os builds provisórios `tests/p1_provisorio` e `tests/p2_provisorio` não são mais necessários
(o CMake da raiz faz tudo), mas ficaram: só apagar com autorização dela.

## Decisões tomadas (e por quê)

1. **Câmera do jeito da aula 12** (contrato v5): base ic, jc, kc (Kc = E − At; Upv = Up − E;
   Ic = Upv × kc; jc = kc × ic) e as matrizes M_c->w (colunas ic, jc, kc, E) e M_w->c
   (linhas ic, jc, kc e −(ic·E), −(jc·E), −(kc·E)). O pixel é calculado em coordenadas de câmera,
   como na aula 02 (x_lc, y_lc, z_lc = −d), e o raio é levado ao mundo por M_c->w.
   O professor transforma a CENA para coordenadas de câmera; nós levamos o RAIO para o mundo
   com a mesma matriz (é a inversa da conta dele e dá o mesmo resultado), para não ter de
   transformar os 59 objetos a cada imagem e para o pick devolver pontos no mundo.
2. **Oblíqua com sinal invertido em relação ao plano**: dr = normalize(−L cosφ, −L senφ, −1) em
   coordenadas de câmera. Com o sinal do plano, a profundidade descia para a esquerda e a imagem
   mostrava quase só o teto. Assim, φ é o ângulo em que a profundidade aparece na imagem (subindo
   para a direita), como nos desenhos cavaleira/cabinet. O ângulo com a normal continua arctg(L).
3. **Janelas da ortográfica e da oblíqua**: nelas cada raio nasce no seu ponto da janela, então a janela
   tem de caber dentro do quarto (altura de no máximo 5.8). Ortográfica: olho (5, 2.9, 9.5), ±2.9 (o plano
   dizia ±3.2, que mostrava céu abaixo do piso e acima do teto). Oblíqua (14/12): olho (5, 2.9, 8.3), centro
   (0.8, 0), meia-largura 2.9. A versão anterior (olho z = 9.5, centro (1.0, 0.3), meia-largura 3.6) ia de
   y = −0.3 a 6.9 e mostrava uma faixa de céu embaixo e a face de fora do teto em cima. Olho mais perto =
   menos deslocamento L·profundidade·(cos φ, sen φ): cabem coração, cama, mesa, uma cadeira e o tapete.
4. **Transformações do painel em torno do centro do objeto** (T(c)·M·T(−c), c = centro da caixa
   envolvente) para girar, escalar e cisalhar; translação e espelho usam a matriz direto.
   (14/12) Ao clicar num objeto, o ponto do eixo arbitrário e o ponto do plano do espelho passam a
   ser o centro dele (antes o eixo passava pela origem e o objeto ia parar fora do quarto). O painel
   mostra o resultado de cada transformação: em vermelho se foi recusada (cisalhamento ou escala não
   uniforme em esfera, cilindro ou cone) ou se o objeto saiu do 1º octante; em verde se deu certo.
   (14/12) Painel Luzes ganhou Posicao (pontual e spot), Aponta para (spot) e Direcao (viaja) (sol);
   as direções são normalizadas ao digitar. Painel do objeto ganhou Cor (kd = ka), Brilho ks e Expoente m:
   muda só o objeto clicado (cada objeto tem a própria cópia do material); com textura (piso) não tem efeito.
   As cores do painel aparecem de 0 a 1 (ImGuiColorEditFlags_Float), iguais ao código.
   (15/12) Botão "Espelhar copia" (App::mirrorCopyOfSelected): copia o objeto clicado, espelha só a
   cópia (nome + "_espelho") e a acrescenta à cena; o original fica. Pedido do professor: espelho que não
   apaga o anterior, como a cadeira 2 em relação à cadeira 1. "Restaurar cena" apaga as cópias.
   (15/12) Teclas E/C sobem e descem a câmera (translação no y do mundo: Eye, At e Up andam juntos) e
   setas cima/baixo inclinam a visada 5° (App::tiltCamera: rotação de At e Up em torno do eixo pelo olho
   com direção ic, por quatérnio, Matrix4::rotationAroundAxis). Seguram e repetem como W/A/S/D.
   Setas esquerda/direita viram a visada 5° (App::turnCamera: rotação de At e Up em torno do eixo
   vertical do mundo (0, 1, 0) que passa pelo olho, pelo mesmo quatérnio).
5. **Pick**: posição do cursor em coordenadas da JANELA; a imagem ocupa 500x500 dela, então o pixel é
   (x, y) numa imagem 500x500, o mesmo raio da renderização final. O painel do objeto abre sozinho.
6. **App em 3 arquivos da mesma classe**: App.cpp (laço, pick, teclado, salvar), Display.cpp
   (o Display do professor virou App::drawImage, com o tratamento de Retina) e AppPanels.cpp (ImGui).
7. **Salvar PNG** sempre em 500x500 (renderiza antes se a tela estiver com a prévia), com nome
   descritivo (perspectiva_1pf, perspectiva_2pf, ortografica, obliqua, ..._zoom_in) e sem sobrescrever (_2, _3).
8. **Restaurar cena** monta o quarto de novo, mas mantém a câmera e as luzes atuais.
9. Tecla extra **R** (renderizar 500x500), além das do plano; **Esc** fecha.
   **W/A/S/D** (pedido dela, 08/12) andam com a câmera: W = −kc (frente), S = +kc, A = −ic, D = +ic,
   passo 0.25; E, At e Up andam o mesmo vetor (translação da câmera, a orientação não muda); segurar a
   tecla repete. Por isso **salvar PNG passou de S para Ctrl+S** (Cmd+S no Mac); o botão do painel continua.
10. `.gitignore` ganhou `output/` (imagens salvas não vão para o repositório).
11. **Pasta assets no Windows com acentos** (08/12, problema visto no PC dela: "piso sem textura",
    caminho com "Computação Gráfica"): novo `header/AssetsDir.h` com `findAssetsDir()`, que tenta
    primeiro caminhos relativos sem acento ("assets", "../assets", "../../assets") e só depois o
    caminho completo. Usado no main.cpp e nos 3 testes.
12. **No Windows com Ninja** o executável fica em `build\quarto.exe` (não em `build\Release\`), e no
    PowerShell é preciso `.\` antes: `.\build\quarto.exe`.

## Divergências entre o plano e o material do professor

1. **Câmera**: plano usava u, v, w e montava o raio direto no mundo; professor usa ic, jc, kc e as
   matrizes de mudança de sistema de coordenadas. Resolvido: contrato v5 segue o professor (decisão 1).
2. **Oblíqua**: o capítulo 5 define pelo ângulo do projetor com o plano (cavaleira 45°, cabinet
   arctg(1/2) com a normal), o que bate com L; o sinal do plano foi invertido por estética (decisão 2).

## Pendências

- [ ] Ensaiar o roteiro (`docs/roteiro_apresentacao.md`) do começo ao fim, medindo o tempo.
- [ ] Gerar as imagens de reserva em `output/` na máquina da apresentação.
- [ ] Testar a compilação no Mac e no Windows de alguém da equipe (aqui foi testado no Linux).
- [ ] Teto cinza com sombra redonda da luminária (anotado na memória da Pessoa 2): decidir se fica.
