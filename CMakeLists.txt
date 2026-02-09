cmake_minimum_required(VERSION 3.10)
project(NovelWorld)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

# Encontrar SFML
find_package(SFML 3.0 COMPONENTS Graphics Window System REQUIRED)

# Incluir diretórios de cabeçalho
include_directories(${CMAKE_SOURCE_DIR}/includes)
include_directories(${CMAKE_SOURCE_DIR}/includes/imgui)
include_directories(${CMAKE_SOURCE_DIR}/includes/imgui-sfml)
include_directories(${CMAKE_SOURCE_DIR}/src) # Para imports relativos fáceis

# Coletar arquivos fonte do ImGui e ImGui-SFML
file(GLOB IMGUI_SOURCES "includes/imgui/*.cpp")
file(GLOB IMGUI_SFML_SOURCES "includes/imgui-sfml/*.cpp")

# Adicionar executável
add_executable(NovelWorld 
    src/main.cpp 
    src/World/WorldMap.cpp
    ${IMGUI_SOURCES}
    ${IMGUI_SFML_SOURCES}
)

# Linkar bibliotecas
target_link_libraries(NovelWorld sfml-graphics sfml-window sfml-system GL)
