// AssetsDir.h  (dono: Pessoa 3) — onde está a pasta assets/ (imagem do piso).
// Usado pelo main.cpp e pelos testes.
//
// Problema que resolve: no Windows, um caminho completo com acentos
// (ex.: "...\Computação Gráfica\...\assets") pode não abrir com fopen, e o piso
// fica sem textura. Por isso tentamos primeiro caminhos RELATIVOS, sem acentos:
//   "assets"        quando o programa roda da pasta do projeto;
//   "../assets"     quando roda de dentro de build/;
//   "../../assets"  quando roda de dentro de build/Release/ (Visual Studio).
// Se nenhum existir, usamos o caminho completo recebido (fallback).
#pragma once
#include <filesystem>
#include <string>

inline std::string findAssetsDir(const std::string& fallback)
{
    const char* candidates[3] = { "assets", "../assets", "../../assets" };
    for (int i = 0; i < 3; i++) {
        std::string dir = candidates[i];
        if (std::filesystem::exists(dir + "/piso_madeira.png")) return dir;
    }
    return fallback;
}
