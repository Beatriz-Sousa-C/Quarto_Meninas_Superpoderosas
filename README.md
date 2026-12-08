# Quarto_Meninas_Superpoderosas
Trabalho de Computação Gráfica

## O que é

Ray casting em C++17 do quarto das Meninas Superpoderosas (Computação Gráfica I, UFC).
Janela com a imagem 500x500 e um painel (Dear ImGui) para câmera, projeções, luzes,
pick e transformações. Bibliotecas: GLFW e Dear ImGui (baixadas pelo CMake), stb_image
e stb_image_write (em `third_party/`). Toda a matemática é nossa.

## Como compilar

Precisa de CMake 3.16+, um compilador C++17 e internet na primeira configuração
(o CMake baixa o GLFW 3.5.1 e o Dear ImGui v1.93.1). Compile sempre em **Release**.

### macOS
```
xcode-select --install          # se ainda não tiver as ferramentas
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
./build/quarto
```
Para abrir no Xcode: `cmake -S . -B build-xcode -G Xcode` e escolha o esquema **Release**.

### Windows (Visual Studio 2022)
```
cmake -S . -B build -G "Visual Studio 17 2022"
cmake --build build --config Release
.\build\Release\quarto.exe
```
Se o CMake usar o Ninja (a saída mostra `[71/71] Linking ...`), o executável fica direto em
`build`: rode `.\build\quarto.exe`. No PowerShell o `.\` no começo é obrigatório.

### Linux (Ubuntu/Debian)
```
sudo apt install build-essential cmake git libgl1-mesa-dev xorg-dev
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
./build/quarto
```

## Testes
```
./build/test_geometry      # Pessoa 1: interseções, malha, textura
./build/test_transforms    # Pessoa 2: matrizes, quatérnio, luzes, 1º octante
./build/test_camera        # Pessoa 3: câmera, projeções, zoom, pick, render 500x500
```
Cada teste imprime PASSOU ou FALHOU.

## Atalhos de teclado (plano B da interface)
`1` `2` `3`: perspectiva com 1, 2 e 3 pontos de fuga · `P`: perspectiva · `O`: ortográfica ·
`Q`: oblíqua · `+` `-`: zoom in e zoom out · `W` `A` `S` `D`: andar com a câmera (frente, esquerda, trás, direita) ·
`R`: renderizar 500x500 · `Ctrl+S` (`Cmd+S` no Mac): salvar PNG em `output/` · `Esc`: sair.

## Onde está cada coisa
`docs/contrato.h` (contrato da equipe), `docs/memoria_pessoa*.md` (estado e decisões),
`docs/explicacao_pessoa*.md` (como explicar no quadro), `docs/roteiro_apresentacao.md`.
