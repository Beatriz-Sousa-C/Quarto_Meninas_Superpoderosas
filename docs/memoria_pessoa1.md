# Memória da Pessoa 1 (Geometria e Aparência)

Arquivo de continuidade: o que foi feito, por quê, o que falta e o que lembrar.
Atualizar a cada etapa. Se abrir uma conversa nova com a IA, mande este arquivo junto.

## Estado atual (08/12/2026)

- Branch: `p1-geometria` (o plano pede uma branch por pessoa e PR para a `main`).
- Todas as 10 etapas da Pessoa 1 feitas. `test_geometry`: **14/14 PASSOU** (8 de aceitação + 6 extras).
- O repositório estava vazio, então também criei a base que seria da Etapa 0 (Pessoa 3):
  `header/` (todos os headers do contrato, copiados sem mudança) e `Vector3`, `Color`, `Ray`,
  `Framebuffer` do professor (sem mudança), mais `third_party/stb_image*.h`.
  **Não** criei o `CMakeLists.txt` da raiz, nem stubs nos arquivos das Pessoas 2 e 3.

| Etapa | Arquivo | Situação |
|---|---|---|
| 1 Sphere | src/objects/Sphere.cpp | pronto (fórmula do professor + 2ª raiz) |
| 2 AABB | src/AABB.cpp | pronto (placas / slabs) |
| 3 Mesh | src/objects/Mesh.cpp | pronto; `boxAt` provisório sem matriz (ver pendências) |
| 4 Cylinder | src/objects/Cylinder.cpp | pronto (notação da aula 6: Cb, dc, M) |
| 5 Cone | src/objects/Cone.cpp | pronto (cos^2θ, base opcional) |
| 6 Quad | src/objects/Quad.cpp | pronto (preenche hit.u, hit.v) |
| 7 Texture | src/Texture.cpp + assets/piso_madeira.png | pronto (imagem gerada por nós, sem emenda) |
| 8 Palette | src/scene/Palette.cpp | pronto (14 materiais da tabela 4.2) |
| 9 Móveis | src/scene/SceneFurniture.cpp | pronto (+ coração na cabeceira e barra da colcha) |
| 10 Testes | tests/test_geometry.cpp | pronto |

## Como compilar e testar (enquanto não existe o CMake da Pessoa 3)

```
cmake -S tests/p1_provisorio -B build-p1 -DCMAKE_BUILD_TYPE=Release
cmake --build build-p1
./build-p1/test_geometry
```
`tests/p1_provisorio/` tem um CMake e stubs dos `transform()` **só para esse teste**.
Pode ser apagado quando o CMake principal existir.

## Decisões tomadas (e por quê)

1. **Triângulo pelo método do professor (coordenadas baricêntricas)**, e não pelo teste de sinais
   das arestas do plano. É o que está na aula 08-11 e no texto "Validação de um ponto de interseção
   raio/triângulo": c1 = v·(r2 × n)/2At, c2 = v·(n × r1)/2At, c3 = 1 − (c1 + c2). Dá o mesmo resultado.
2. **Notação da aula 6 no cilindro**: Cb, dc, R, H e M = I − dc dc^T (no código, M·x = x − (x·dc) dc).
3. **boxAt sem Matrix4 por enquanto**: faz a mesma conta da escala + translação direto nos vértices.
   A versão com matrizes está escrita no comentário, pronta para trocar.
4. **bounds() exato do cilindro e do cone** (R·sqrt(1 − dc.x^2) etc.). A versão "centro ± R" deixaria
   o tapete com y negativo e o verificador do octante daria alarme falso.
5. **Textura do piso feita por nós** (script Python, tábuas claras, sem emenda, 512×512). Sem
   problema de licença. Tábuas no sentido de z (profundidade), para as linhas apontarem para o ponto de fuga.
6. **Colchão** não tem material na tabela 4.2: usei `pillow` (branco). Fica quase todo coberto.
7. **Extras de direção de arte** (fora da tabela 4.1, fáceis de remover):
   - coração na cabeceira: quadrado girado 45° com T(c)·Rz(45)·T(−c) + 2 discos (material `furniture`);
     mostra mais uma rotação e a composição de matrizes;
   - "barra" de cada faixa da colcha no pé da cama (`colcha_barra_*`), para as 3 cores aparecerem
     de frente, como na imagem de referência.
8. **Bonecas em cima da cama: não fazer.** Já estavam cortadas no plano; cabeça grande + olhos +
   cabelo exigiriam elipsoides (escala não uniforme, que nosso contrato não permite em esferas) ou
   malhas com muitos triângulos, ficariam com uns 30 px na imagem 500×500 e não valem ponto no barema.

## Divergências entre o plano/contrato e o material do professor (levar à equipe)

1. **Estrutura da malha**: o professor ensina "ListMesh" com 3 listas (vértices, ARESTAS e faces;
   na aula 08-11 as faces apontam para arestas). O contrato só tem vértices e faces (faces por índice
   de vértice, como no texto do tetraedro). Para o ray casting não faz falta, mas o professor pode
   perguntar. Se a equipe quiser, dá para acrescentar `std::vector<Edge> edges` na Mesh (muda o contrato).
2. **Teste do triângulo**: plano = sinais de arestas; professor = baricêntricas. Usei o do professor (item 1 acima).
3. **Caminho do ObjectTransforms.cpp**: o comentário em `header/Object.h` diz `src/ObjectTransforms.cpp`,
   os prompts dizem `src/math/ObjectTransforms.cpp`. Usar `src/math/`.
4. **Esfera**: o professor rejeita com `t < tMin || t > tMax` (aceita t = tMax); o contrato diz
   `tMin < t < tMax`. Mantive a do professor na esfera; nas outras primitivas uso o estrito. Sem efeito prático.
5. **Textura**: na aula 11 a imagem cobre o plano uma vez (fx, fz); nós repetimos 4×4 (tilesU, tilesV).
   É extensão, não conflito.

## Pendências e combinações com as outras pessoas

- [ ] **Pessoa 2**: quando `Matrix4::scale/translation` e `Mesh::transform` existirem, trocar o corpo
      de `Mesh::boxAt` pela versão com matrizes (está no comentário) e rodar o teste de novo.
- [ ] **Pessoa 2**: `Cylinder::transform` precisa funcionar para o disco da cabeceira
      (rotationX(90) e depois translation(5, 1.8, 0.2)); `Mesh::transform` + `rotationZ` para o coração.
      Até lá, com stubs, o disco fica na origem e o coração fica um quadrado.
- [ ] **Pessoa 2 (sugestão de arte)**: com as luzes do plano a cena fica escura (ver `docs/previa_p1_iluminacao.png`).
      Na prévia ficou bom com ambiente ≈ (0.38, 0.35, 0.36) e pontual ≈ (0.72, 0.67, 0.64).
      A esfera da luminária faz uma sombra redonda escura no teto (fisicamente certo, mas feio).
- [ ] **Pessoa 3**: no CMake, `Texture.cpp` inclui `"../third_party/stb_image.h"` (caminho relativo,
      funciona sem configurar nada). O `assetsDir` passado para `buildBedroom` deve apontar para `assets/`.
- [ ] **Pessoa 3 (sugestão)**: na câmera padrão (1 ponto de fuga) a mesa e o tapete quase não aparecem;
      talvez abrir a janela para ±0.7.
- [ ] Depois da integração: conferir cores na imagem final 500×500 e ajustar a paleta (bônus de beleza).

## Prévia

`docs/previa_p1_2pf.png`: render da cena com os móveis da Pessoa 1 e versões provisórias,
feitas só para a prévia, das partes das Pessoas 2 e 3 (câmera, Phong, paredes, travesseiros,
cadeiras). Esse código de prévia NÃO está no repositório.
