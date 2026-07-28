cmake_minimum_required(VERSION 3.20)

project(
    VoxelSimulation
    VERSION 1.0.0
    LANGUAGES C CXX
)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# raylib ayarları
set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(BUILD_GAMES OFF CACHE BOOL "" FORCE)

add_subdirectory(external/raylib)

# Dear ImGui
add_library(imgui STATIC
    external/imgui/imgui.cpp
    external/imgui/imgui_draw.cpp
    external/imgui/imgui_tables.cpp
    external/imgui/imgui_widgets.cpp
)

target_include_directories(imgui PUBLIC
    external/imgui
)

# raylib ve Dear ImGui bağlantısı
add_library(rlimgui STATIC
    external/rlimgui/rlImGui.cpp
)

target_include_directories(rlimgui PUBLIC
    external/rlimgui
    external/imgui
    external/raylib/src
)

target_link_libraries(rlimgui PUBLIC
    raylib
    imgui
)

# Oyun
add_executable(VoxelSimulation
    src/main.cpp
    src/Block.cpp
    src/World.cpp
)

target_include_directories(VoxelSimulation PRIVATE
    include
)

target_link_libraries(VoxelSimulation PRIVATE
    raylib
    imgui
    rlimgui
)

# Visual Studio'da başlangıç projesi
set_property(
    DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
    PROPERTY VS_STARTUP_PROJECT VoxelSimulation
)

# assets klasörünü exe'nin yanına kopyala
add_custom_command(
    TARGET VoxelSimulation
    POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_CURRENT_SOURCE_DIR}/assets
        $<TARGET_FILE_DIR:VoxelSimulation>/assets
)