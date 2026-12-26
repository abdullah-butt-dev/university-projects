#!/bin/bash
# Builds the WebAssembly version of the game.
# Output: web/build/ (index.html, index.js, index.wasm, index.data) and web/ludo-game-web.zip (for itch.io).
# Run it from any folder after activating Emscripten (see README: "Build the web version").
set -e
cd "$(dirname "$0")/.."
if ! command -v emcc >/dev/null 2>&1; then
    echo "emcc not found. Activate Emscripten first: source /path/to/emsdk/emsdk_env.sh"
    exit 1
fi
mkdir -p web/build
em++ src/main.cpp src/config.cpp src/state.cpp src/rules.cpp src/ai.cpp src/draw_helpers.cpp \
     src/board_view.cpp src/screens.cpp src/controller.cpp src/sound.cpp src/savegame.cpp src/storage.cpp src/platform_sdl.cpp \
     -std=c++17 -O2 -sUSE_SDL=2 -sALLOW_MEMORY_GROWTH=1 -sMINIFY_HTML=0 \
     --preload-file assets \
     --shell-file web/shell.html \
     -o web/build/index.html
PY=$(command -v python3 || command -v python)
rm -f web/ludo-game-web.zip
(cd web/build && "$PY" -m zipfile -c ../ludo-game-web.zip index.html index.js index.wasm index.data)
echo "Done: web/ludo-game-web.zip"
