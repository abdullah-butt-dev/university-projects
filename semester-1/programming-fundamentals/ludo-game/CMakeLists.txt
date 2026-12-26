cmake_minimum_required(VERSION 3.16)
project(LudoGame LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)

# Desktop build uses SFML (default). SDL2 is the back-end used for WebAssembly.
set(LUDO_BACKEND "SFML" CACHE STRING "Graphics back-end: SFML or SDL2")

set(GAME_SOURCES
    src/main.cpp src/config.cpp src/state.cpp src/rules.cpp src/ai.cpp
    src/draw_helpers.cpp src/board_view.cpp src/screens.cpp src/controller.cpp
    src/sound.cpp src/savegame.cpp src/storage.cpp)

if(LUDO_BACKEND STREQUAL "SDL2")
    find_package(SDL2 REQUIRED)
    add_executable(LudoGame ${GAME_SOURCES} src/platform_sdl.cpp)
    target_link_libraries(LudoGame SDL2::SDL2)
else()
    find_package(SFML 2 COMPONENTS graphics window system audio REQUIRED)
    add_executable(LudoGame ${GAME_SOURCES} src/platform_sfml.cpp)
    target_link_libraries(LudoGame sfml-graphics sfml-window sfml-system sfml-audio)
endif()

# Optional: game-logic test (no window needed).  cmake --build build --target ludo_tests
add_executable(ludo_tests EXCLUDE_FROM_ALL tests/sim.cpp tests/platform_stub.cpp
    src/config.cpp src/state.cpp src/rules.cpp src/ai.cpp src/sound.cpp src/savegame.cpp)
target_include_directories(ludo_tests PRIVATE src)
