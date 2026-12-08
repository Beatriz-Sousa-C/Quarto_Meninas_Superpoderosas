# Memória da Pessoa 1 (Geometria e Aparência)

Arquivo de continuidade: o que foi feito, por quê, o que falta e o que lembrar.
Atualizar a cada etapa. Se abrir uma conversa nova com a IA, mande este arquivo junto.

## REGRAS DA DONA DO TRABALHO (ler antes de qualquer mudança)

- **Não remover NADA do projeto sem permissão explícita dela.**
- Os extras de beleza (coração na cabeceira e barras da colcha no pé da cama) **ficam**.
- Prioridade: ficar **fiel ao que o professor explica**, mesmo que isso mude o contrato.

## Estado atual (08/12/2026)

- Branch: `p1-geometria`. Desenvolvimento em branches; **sem PR para a `main` até ela pedir**.
- Todas as 10 etapas da Pessoa 1 feitas. `test_geometry`: **17/17 PASSOU** (9 de aceitação + 8 extras).
- O repositório estava vazio, então também criei a base que seria da Etapa 0 (Pessoa 3):
  `header/` (todos os headers do contrato, copiados sem mudança) e `Vector3`, `Color`, `Ray`,
  `Framebuffer` do professor (sem mudança), mais `third_party/stb_image*.h`.
  **Não** criei o `CMakeLists.txt` da raiz, nem stubs nos arquivos das Pessoas 2 e 3.

| Etapa | Arquivo | Situação |
|---|---|---|
| 1 Sphere | src/objects/Sphere.cpp | pronto (fórmula do professor + 2ª raiz) |
| 2 AABB | src/AABB.cpp | pronto (placas / slabs) |
| 3 Mesh | src/objects/Mesh.cpp | pronto, com listas de vértices, arestas e faces (aula); `boxAt` provisório sem matriz |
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
6. **Colchão** não tem material na tabela 4.2: a equipe escolheu o **azul da colcha** (`sheetBlue`).
7. **Extras de direção de arte** (fora da tabela 4.1; **decisão: ficam, não remover**):
   - coração na cabeceira: quadrado girado 45° com T(c)·Rz(45)·T(−c) + 2 discos (material `furniture`);
     mostra mais uma rotação e a composição de matrizes;
   - "barra" de cada faixa da colcha no pé da cama (`colcha_barra_*`), para as 3 cores aparecerem
     de frente, como na imagem de referência.
8. **Bonecas em cima da cama: não fazer.** Já estavam cortadas no plano; cabeça grande + olhos +
   cabelo exigiriam elipsoides (escala não uniforme, que nosso contrato não permite em esferas) ou
   malhas com muitos triângulos, ficariam com uns 30 px na imagem 500×500 e não valem ponto no barema.

## Mudanças no contrato (versão 2, 08/12/2026, aprovadas por ela; avisar a equipe)

O contrato completo atualizado está em `docs/contrato.h` (os arquivos de `header/` já estão iguais a ele).

1. **Mesh com a estrutura da aula 08-11**: lista de vértices, lista de ARESTAS (`Edge {v1, v2}`) e
   lista de faces em que cada face aponta para 3 arestas (`Face {e1, e2, e3, normal}`), em sequência
   anti-horária vista de fora. Novos membros: `edges`, `faceVertices()` (algoritmo do texto "Validação
   de um ponto de interseção raio/triângulo": V1 = vértice comum às arestas 1 e 2), `addTriangle(a, b, c)`
   e `findOrAddEdge()`. O cubo unitário agora tem 8 vértices, 18 arestas e 12 faces.
   - `flipFaces()` agora troca **e1 <-> e2** (antes trocava b <-> c). Para a Pessoa 2 nada muda no uso:
     o `Mesh::transform` continua chamando `flipFaces()` e `recomputeNormalsAndBounds()`.
   - Quem acessava `face.a/b/c` deve usar `faceVertices(face, v1, v2, v3)`.
   - O professor acha o vértice comum com produtos/divisões dos ids (supõe ids a partir de 1);
     como nossos índices começam em 0, comparamos direto. Explicar isso se ele perguntar.
2. **Caminho do ObjectTransforms.cpp**: `header/Object.h` agora diz `src/math/ObjectTransforms.cpp`.

## Divergências entre o plano e o material do professor (resolvidas)

1. **Teste do triângulo**: plano = sinais de arestas; professor = baricêntricas. **Decisão: seguir o do professor.**
2. **Estrutura da malha** e **caminho do ObjectTransforms.cpp**: resolvidos acima (contrato v2).
3. **Esfera**: o professor rejeita com `t < tMin || t > tMax` (aceita t = tMax); o contrato diz
   `tMin < t < tMax`. Mantive a do professor na esfera; nas outras primitivas uso o estrito. Sem efeito prático.
4. **Textura**: na aula 11 a imagem cobre o plano uma vez (fx, fz); nós repetimos 4×4 (tilesU, tilesV).
   É extensão, não conflito.

## Respostas dela (08/12/2026)

- **Sem PR para a `main` por enquanto**: o desenvolvimento continua em branches. Não abrir PR nem fazer merge sem ela pedir.
- **As Pessoas 2 e 3 ainda não têm código.** A base que criei na `p1-geometria` (`header/`, Vector3,
  Color, Ray, Framebuffer, `third_party/`) vale como base: as Pessoas 2 e 3 devem criar as branches delas
  a partir da `p1-geometria` (ou copiar esses arquivos sem mudar), para não haver duas versões dos mesmos arquivos.
- Sugestão de luzes: anotada abaixo, como sugestão para a Pessoa 2.

## Sugestões para a Pessoa 2 (de direção de arte) — luzes APLICADAS em 08/12 na branch p2-transformacoes

- **Luzes**: com os valores do plano (ambiente 0.25, pontual 0.45) o quarto fica escuro
  (comparação em `docs/previa_p1_iluminacao.png`). Na prévia ficou bom com:
  - luz ambiente ≈ (0.38, 0.35, 0.36);
  - luz pontual "luz_teto" ≈ (0.72, 0.67, 0.64) (os valores do plano × 1.6);
  - spot e sol como no plano.
- **Sombra no teto**: a esfera da luminária bloqueia a luz pontual que está logo abaixo dela e deixa
  um círculo escuro no teto. É fisicamente certo, mas fica feio; vale ela testar outra altura da luz.

## Pendências e combinações com as outras pessoas

- [ ] **Equipe**: avisar sobre o contrato v2 (`docs/contrato.h`): Mesh com arestas e caminho do ObjectTransforms.

- [x] (feito na branch `p2-transformacoes`) quando `Matrix4::scale/translation` e `Mesh::transform` existirem, trocar o corpo
      de `Mesh::boxAt` pela versão com matrizes (está no comentário) e rodar o teste de novo.
- [x] (feito na branch `p2-transformacoes`) `Cylinder::transform` precisa funcionar para o disco da cabeceira
      (rotationX(90) e depois translation(5, 1.8, 0.2)); `Mesh::transform` + `rotationZ` para o coração.
      Até lá, com stubs, o disco fica na origem e o coração fica um quadrado.
- [ ] **Pessoa 2**: passar a ela as "Sugestões para a Pessoa 2" acima.
- [ ] **Pessoa 3**: no CMake, `Texture.cpp` inclui `"../third_party/stb_image.h"` (caminho relativo,
      funciona sem configurar nada). O `assetsDir` passado para `buildBedroom` deve apontar para `assets/`.
- [ ] **Pessoa 3 (sugestão)**: na câmera padrão (1 ponto de fuga) a mesa e o tapete quase não aparecem;
      talvez abrir a janela para ±0.7.
- [ ] Depois da integração: conferir cores na imagem final 500×500 e ajustar a paleta (bônus de beleza).

## Prévia

`docs/previa_p1_2pf.png`: render da cena com os móveis da Pessoa 1 e versões provisórias,
feitas só para a prévia, das partes das Pessoas 2 e 3 (câmera, Phong, paredes, travesseiros,
cadeiras). Esse código de prévia NÃO está no repositório.
