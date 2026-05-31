cmake_minimum_required(VERSION 3.20)
project(PathfindingAlgorithms LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)
FetchContent_Declare(
    SDL3
    GIT_REPOSITORY https://github.com/libsdl-org/SDL.git
    GIT_TAG main
)
set(SDL_SHARED OFF)
set(SDL_STATIC ON)
FetchContent_MakeAvailable(SDL3)

# =========================================================
# SDL3_ttf
# =========================================================
FetchContent_Declare(
    SDL3_ttf
    GIT_REPOSITORY https://github.com/libsdl-org/SDL_ttf.git
    GIT_TAG main
)
set(SDL3TTF_VENDORED ON)   # tells SDL_ttf to fetch freetype itself
set(BUILD_SHARED_LIBS OFF)
FetchContent_MakeAvailable(SDL3_ttf)

# =========================================================
# ImGui
# =========================================================
set(IMGUI_DIR ${CMAKE_SOURCE_DIR}/external/imgui)

set(IMGUI_SRC
    ${IMGUI_DIR}/imgui.cpp
    ${IMGUI_DIR}/imgui_draw.cpp
    ${IMGUI_DIR}/imgui_tables.cpp
    ${IMGUI_DIR}/imgui_widgets.cpp
    ${IMGUI_DIR}/backends/imgui_impl_sdl3.cpp
    ${IMGUI_DIR}/backends/imgui_impl_sdlrenderer3.cpp
)

# =========================================================
# Sources
# =========================================================
file(GLOB_RECURSE SRC CONFIGURE_DEPENDS src/*.cpp)

add_executable(PathfindingAlgorithms
    ${SRC}
    ${IMGUI_SRC}
)

target_compile_definitions(PathfindingAlgorithms PRIVATE
    SDL_MAIN_HANDLED
)

target_include_directories(PathfindingAlgorithms PRIVATE
    src
    ${SDL3_SOURCE_DIR}/include
    ${SDL3_ttf_SOURCE_DIR}/include
    ${IMGUI_DIR}
    ${IMGUI_DIR}/backends
)

target_link_libraries(PathfindingAlgorithms PRIVATE
    SDL3::SDL3-static
    SDL3_ttf::SDL3_ttf-static

)

set_target_properties(PathfindingAlgorithms PROPERTIES
    WIN32_EXECUTABLE FALSE
)