# Memória da Pessoa 2 (Transformações e Iluminação)

Arquivo de continuidade: o que foi feito, por quê, o que falta e o que lembrar.
Se abrir uma conversa nova com a IA, mande este arquivo junto (e o `memoria_pessoa1.md`).

## REGRAS DA DONA DO TRABALHO (valem para todas as pessoas)

- **Não remover NADA do projeto sem permissão explícita dela.**
- Prioridade: ficar **fiel ao que o professor explica**, mesmo que isso mude o contrato.
- Desenvolvimento em branches; **sem PR para a `main` até ela pedir**.

## Estado atual (08/12/2026)

- Branch: `p2-transformacoes`, criada a partir da `p1-geometria` (as Pessoas 2 e 3 não tinham código,
  então a base da Pessoa 1 vale para todas).
- Todas as 14 etapas da Pessoa 2 feitas. `test_transforms`: **28/28 PASSOU** (11 de aceitação + 17 extras).
  `test_geometry` continua 17/17.
- O quarto inteiro (Pessoas 1 e 2) tem 57 objetos e passa no `checkFirstOctant`.

| Etapa | Arquivo | Situação |
|---|---|---|
| 1 Matrix4 básica | src/math/Matrix4.cpp | pronto |
| 2 transform() | src/math/ObjectTransforms.cpp | pronto (malha/quad: qualquer afim; esfera/cilindro/cone: só similaridade) |
| 3 Rotações x, y, z | src/math/Matrix4.cpp | pronto |
| 4 Quatérnio | src/math/Quaternion.cpp | pronto, na notação do professor (contrato v3) |
| 5 Cisalhamento | src/math/Matrix4.cpp | pronto |
| 6 Espelho | src/math/Matrix4.cpp | pronto |
| 7 isSimilarity | src/math/Matrix4.cpp | pronto |
| 8 Luzes | src/lights/*.cpp | pronto (pontual, spot, direcional; ambiente = scene.ambientLight) |
| 9 Phong + sombra | src/lights/PhongShader.cpp | pronto (especular só com n·l > 0) |
| 10 Octante | src/scene/OctantCheck.cpp | pronto |
| 11 Quarto | src/scene/SceneRoom.cpp | pronto (paredes, teto, janela vazada, moldura, porta) |
| 12 Peças transformadas | src/scene/SceneTransformed.cpp | pronto |
| 13 Luzes da cena | src/scene/SceneLights.cpp | pronto, **calibrado** (ambiente 0.38, luz_teto 0.72) |
| 14 Testes | tests/test_transforms.cpp | pronto |

## Como compilar e testar (enquanto não existe o CMake da Pessoa 3)

```
cmake -S tests/p2_provisorio -B build-p2 -DCMAKE_BUILD_TYPE=Release
cmake --build build-p2
./build-p2/test_transforms
./build-p2/test_geometry
```
`tests/p2_provisorio/stubs_pessoa3.cpp` só tem o construtor vazio da Camera (Pessoa 3), porque a Scene tem uma câmera.

## Decisões tomadas (e por quê)

1. **Quatérnio na notação do professor** (texto "Rotações Usando Quatérnios"): q = (v, w), produto pela
   eq. 11, rotação q ⋄ (p, 0) ⋄ q* (eq. 18) e matriz da eq. 27 (diagonal vqx^2 − vqy^2 − vqz^2 + wq^2 etc.).
   Isso mudou o contrato (v3). Ninguém usava o quatérnio direto: a Pessoa 3 usa `Matrix4::rotationAroundAxis`.
2. **Eixo arbitrário por quatérnio**: M = T(P) · R(q) · T(−P). O capítulo 4 também mostra o método por
   mudança de sistema de coordenadas; o barema pede só um dos dois.
3. **Cisalhamento**: parâmetro = tg(γ) do capítulo 4 (x' = x + tg(γ) y = x + shxy y).
4. **Normais das malhas pela matriz do professor** (decisão dela, 08/12): `Matrix4::normalMatrix()` calcula
   (M^-1)^T (texto "Matriz de Transformação dos Vetores Normais"), e o `Mesh::transform` faz n' = (M^-1)^T n,
   normalizada. A inversa sai da matriz dos cofatores: (M^-1)^T = C / det(M). O `flipFaces` continua depois
   do espelho, para a volta das arestas ficar anti-horária e coerente com a normal. Teste mostra que dá o mesmo
   que recalcular pelos vértices, e a imagem da cena saiu idêntica pixel a pixel. Contrato v4:
   + `Matrix4::normalMatrix()` e + `Mesh::recomputeBounds()` (no Mesh.cpp, arquivo da Pessoa 1).
   O Quad não guarda normal: ela sai de eU x eV, e as arestas (tangentes) são levadas por M, como no texto.
5. **Pés do criado-mudo**: cisalhamento em torno do TOPO de cada pé, M = T(topo) · Sh · T(−topo), para o
   pé continuar preso no corpo e só a ponta de baixo abrir 0.15 para fora.
6. **Travesseiro azul**: −25° (não +25°) no eixo normalize(1, 0.4, 0) pela aresta de trás e de baixo.
   Com +25° a frente afundava no colchão; com −25° a frente levanta.
7. **Cadeira 2**: cópia de cada peça da cadeira 1 (`std::make_shared<Mesh>(*peça)`), renomeada `cadeira2_*`
   e espelhada. O espelho tem det = −1 e o `Mesh::transform` chama `flipFaces`.
8. **Mesh::boxAt (arquivo da Pessoa 1) trocado pela versão com matrizes**: era a pendência da Pessoa 1
   para quando a Matrix4 existisse. Agora boxAt = escala + translação, como diz o contrato.
   O build provisório da Pessoa 1 (`tests/p1_provisorio`) passou a usar os `transform()` reais; o arquivo
   `tests/p1_provisorio/stubs_outras_pessoas.cpp` ficou sem uso (só apagar com autorização).
10. **Luzes calibradas** (decisão dela, 08/12: "mais parecido com a imagem de referência"):
   ambiente (0.38, 0.35, 0.36) e luz_teto (0.72, 0.67, 0.64), em vez de (0.25, 0.22, 0.24) e (0.45, 0.42, 0.40)
   da tabela 4.3. Spot e sol continuam como na tabela. Os valores da tabela ficaram no comentário.
9. **OctantCheck** tem tolerância de −1e-5 (cos(90°) em float dá −4e-8, não 0).

## Divergências entre o plano e o material do professor

1. **Quatérnio**: contrato (w, x, y, z) × professor (v, w). Resolvido: contrato v3 segue o professor.
2. **Matriz das normais (M^-1)^T**: resolvido, agora o código usa a matriz do professor (decisão 4).
3. **Atenuação da luz pontual**: o capítulo 6 cita o fator 1/(a + b d + c d^2) como opção; o plano não usa.
4. **Esqueleto do professor somava o especular mesmo com n·l <= 0**: corrigido (o plano já pedia).

## Perguntas em aberto para ela

- (nenhuma no momento)

## Pendências e combinações

- [ ] **Pessoa 3**: `buildBedroom` deve chamar, nesta ordem: makePalette → addRoomShell → addFurniture →
      addTransformedPieces → addLights → setDefaultCamera → checkFirstOctant.
- [ ] **Pessoa 3**: o painel de transformações usa as fábricas da Matrix4 (translation, rotationX/Y/Z,
      rotationAroundAxis, scale, shear, mirror) e `objeto->transform(M)`. Esfera, cilindro e cone recusam
      cisalhamento e escala não uniforme (aparece a mensagem no console).
- [ ] Sombra redonda escura no teto (a esfera da luminária bloqueia a luz pontual): decidir se fica.

## Prévia

`docs/previa_p2.png`: cena com o código real das Pessoas 1 e 2 (Phong, sombras, luzes, paredes,
transformações). Só a câmera e o laço de pixels da prévia são provisórios e NÃO estão no repositório.
