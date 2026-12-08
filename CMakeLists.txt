# CMakeLists.txt  (dono: Pessoa 3)
# Alvos: quarto (app), test_geometry, test_transforms, test_camera.
# GLFW e Dear ImGui são baixados pelo FetchContent (precisa de internet na 1ª vez).
cmake_minimum_required(VERSION 3.16)
project(QuartoMeninasSuperpoderosas CXX C)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
# Release por padrão: em Debug uma imagem 500x500 pode levar dezenas de segundos.
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "Tipo de build" FORCE)
endif()

# ---------------------------------------------------------------- dependências
include(FetchContent)
set(GLFW_BUILD_DOCS     OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_TESTS    OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(GLFW_INSTALL        OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_WAYLAND  OFF CACHE BOOL "" FORCE)   # no Linux usa só X11 (pacote xorg-dev)
FetchContent_Declare(glfw
    GIT_REPOSITORY https://github.com/glfw/glfw.git
    GIT_TAG        3.5.1
    GIT_SHALLOW    TRUE)
FetchContent_Declare(imgui
    GIT_REPOSITORY https://github.com/ocornut/imgui.git
    GIT_TAG        v1.93.1
    GIT_SHALLOW    TRUE)
FetchContent_MakeAvailable(glfw imgui)
find_package(OpenGL REQUIRED)

# Dear ImGui não tem CMake próprio: compilamos os arquivos dele aqui,
# com os backends GLFW e OpenGL2 (OpenGL legado, o mesmo do glDrawPixels).
add_library(imgui STATIC
    ${imgui_SOURCE_DIR}/imgui.cpp
    ${imgui_SOURCE_DIR}/imgui_draw.cpp
    ${imgui_SOURCE_DIR}/imgui_tables.cpp
    ${imgui_SOURCE_DIR}/imgui_widgets.cpp
    ${imgui_SOURCE_DIR}/backends/imgui_impl_glfw.cpp
    ${imgui_SOURCE_DIR}/backends/imgui_impl_opengl2.cpp)
target_include_directories(imgui PUBLIC ${imgui_SOURCE_DIR} ${imgui_SOURCE_DIR}/backends)
target_link_libraries(imgui PUBLIC glfw OpenGL::GL)

# ---------------------------------------------------------------- nosso código
# Tudo menos a janela (App) e o main: usado pelo app e pelos testes.
add_library(cena STATIC
    src/Vector3.cpp src/Color.cpp src/Ray.cpp src/Framebuffer.cpp
    src/AABB.cpp src/Texture.cpp src/Material.cpp
    src/objects/Sphere.cpp src/objects/Cylinder.cpp src/objects/Cone.cpp
    src/objects/Quad.cpp src/objects/Mesh.cpp
    src/math/Matrix4.cpp src/math/Quaternion.cpp src/math/ObjectTransforms.cpp
    src/lights/Light.cpp src/lights/PointLight.cpp src/lights/SpotLight.cpp
    src/lights/DirectionalLight.cpp src/lights/PhongShader.cpp
    src/render/Camera.cpp src/render/Renderer.cpp
    src/scene/Palette.cpp src/scene/SceneFurniture.cpp src/scene/SceneRoom.cpp
    src/scene/SceneTransformed.cpp src/scene/SceneLights.cpp src/scene/OctantCheck.cpp
    src/scene/SceneBuilder.cpp src/scene/CameraPresets.cpp)
target_include_directories(cena PUBLIC header src/scene third_party)

add_executable(quarto src/main.cpp src/app/App.cpp src/app/Display.cpp src/app/AppPanels.cpp)
target_include_directories(quarto PRIVATE src)
target_link_libraries(quarto PRIVATE cena imgui)

# ---------------------------------------------------------------- testes
foreach(test_name test_geometry test_transforms test_camera)
    add_executable(${test_name} tests/${test_name}.cpp)
    target_link_libraries(${test_name} PRIVATE cena)
    target_compile_definitions(${test_name} PRIVATE ASSETS_DIR="${CMAKE_SOURCE_DIR}/assets")
endforeach()
