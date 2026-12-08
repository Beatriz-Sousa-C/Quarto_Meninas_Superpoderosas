# BUILD PROVISÓRIO DA PESSOA 2 — roda test_transforms (e test_geometry) enquanto
# o CMakeLists.txt principal (Pessoa 3) não existe. Pode ser apagado depois.
#
#   cmake -S tests/p2_provisorio -B build-p2 -DCMAKE_BUILD_TYPE=Release
#   cmake --build build-p2
#   ./build-p2/test_transforms
#   ./build-p2/test_geometry
cmake_minimum_required(VERSION 3.16)
project(TesteTransformacoesP2 CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()

set(ROOT ${CMAKE_CURRENT_SOURCE_DIR}/../..)

# Pessoa 1 + Pessoa 2 + arquivos do professor (tudo menos câmera, renderer e app).
add_library(cena_p1_p2 STATIC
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
    ${ROOT}/src/math/Matrix4.cpp
    ${ROOT}/src/math/Quaternion.cpp
    ${ROOT}/src/math/ObjectTransforms.cpp
    ${ROOT}/src/lights/Light.cpp
    ${ROOT}/src/lights/PointLight.cpp
    ${ROOT}/src/lights/SpotLight.cpp
    ${ROOT}/src/lights/DirectionalLight.cpp
    ${ROOT}/src/lights/PhongShader.cpp
    ${ROOT}/src/scene/Palette.cpp
    ${ROOT}/src/scene/SceneFurniture.cpp
    ${ROOT}/src/scene/SceneRoom.cpp
    ${ROOT}/src/scene/SceneTransformed.cpp
    ${ROOT}/src/scene/SceneLights.cpp
    ${ROOT}/src/scene/OctantCheck.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/stubs_pessoa3.cpp
)
target_include_directories(cena_p1_p2 PUBLIC ${ROOT}/header ${ROOT}/third_party)

add_executable(test_transforms ${ROOT}/tests/test_transforms.cpp)
target_link_libraries(test_transforms PRIVATE cena_p1_p2)
target_compile_definitions(test_transforms PRIVATE ASSETS_DIR="${ROOT}/assets")

add_executable(test_geometry ${ROOT}/tests/test_geometry.cpp)
target_link_libraries(test_geometry PRIVATE cena_p1_p2)
target_compile_definitions(test_geometry PRIVATE ASSETS_DIR="${ROOT}/assets")
