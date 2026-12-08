# BUILD PROVISÓRIO DA PESSOA 1 — só para rodar test_geometry enquanto o
# CMakeLists.txt principal (Pessoa 3) não existe. Fica dentro de tests/ de
# propósito, para não conflitar com o da raiz. Pode ser apagado depois.
#
#   cmake -S tests/p1_provisorio -B build-p1 -DCMAKE_BUILD_TYPE=Release
#   cmake --build build-p1
#   ./build-p1/test_geometry
cmake_minimum_required(VERSION 3.16)
project(TesteGeometriaP1 CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()

set(ROOT ${CMAKE_CURRENT_SOURCE_DIR}/../..)

# Tudo o que é da Pessoa 1 (mais Vector3, Color, Ray e Framebuffer do professor).
add_library(geometria_p1 STATIC
    ${ROOT}/src/Vector3.cpp
    ${ROOT}/src/Color.cpp
    ${ROOT}/src/Ray.cpp
    ${ROOT}/src/Framebuffer.cpp
    ${ROOT}/src/AABB.cpp
    ${ROOT}/src/Texture.cpp
    ${ROOT}/src/Material.cpp
    ${ROOT}/src/objects/Sphere.cpp
    ${ROOT}/src/objects/Cylinder.cpp
    ${ROOT}/src/objects/Cone.cpp
    ${ROOT}/src/objects/Quad.cpp
    ${ROOT}/src/objects/Mesh.cpp
    ${ROOT}/src/scene/Palette.cpp
    ${ROOT}/src/scene/SceneFurniture.cpp
)
target_include_directories(geometria_p1 PUBLIC ${ROOT}/header ${ROOT}/third_party)

# Desde que a Pessoa 2 entregou a Matrix4 (branch p2-transformacoes), o boxAt
# usa matrizes de verdade: os transform() reais entram no lugar dos stubs.
# (stubs_outras_pessoas.cpp ficou sem uso; só apagar com autorização.)
add_executable(test_geometry
    ${ROOT}/tests/test_geometry.cpp
    ${ROOT}/src/math/Matrix4.cpp
    ${ROOT}/src/math/Quaternion.cpp
    ${ROOT}/src/math/ObjectTransforms.cpp
)
target_link_libraries(test_geometry PRIVATE geometria_p1)
target_compile_definitions(test_geometry PRIVATE ASSETS_DIR="${ROOT}/assets")
