// main.cpp  (dono: Pessoa 3)
// Abre o App: monta o quarto (SceneBuilder) e mostra a janela com a imagem e o painel.
//   ./quarto                 usa a pasta assets/ do projeto
//   ./quarto <pasta_assets>  usa outra pasta de imagens
#include <filesystem>
#include <iostream>
#include "app/App.h"

// A pasta assets/ fica ao lado de src/. __FILE__ é o caminho deste main.cpp
// (mesma ideia do main do professor): .../src/main.cpp -> .../assets
static std::string defaultAssetsDir()
{
    std::filesystem::path sourceFile(__FILE__);
    return (sourceFile.parent_path().parent_path() / "assets").string();
}

int main(int argc, char* argv[])
{
    std::string assetsDir = (argc > 1) ? argv[1] : defaultAssetsDir();
    std::cout << "Pasta de imagens: " << assetsDir << "\n";
    App app(assetsDir);
    return app.run();
}
