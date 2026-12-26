#!/bin/bash
# Builds the WebAssembly version into web/build/ (index.html, index.js, index.wasm, index.data)
# and zips it as ludo-game-web.zip, ready to upload to itch.io.
# Requires the Emscripten SDK (emsdk) - see README.md, section "Web build".
set -e
cd "$(dirname "$0")/.."
mkdir -p web/build
em++ src/main.cpp src/config.cpp src/state.cpp src/rules.cpp src/ai.cpp src/draw_helpers.cpp \
     src/board_view.cpp src/screens.cpp src/controller.cpp src/platform_sdl.cpp \
     -std=c++17 -O2 -sUSE_SDL=2 -sALLOW_MEMORY_GROWTH=1 -sMINIFY_HTML=0 \
     --preload-file assets \
     --shell-file web/shell.html \
     -o web/build/index.html
(cd web/build && rm -f ../ludo-game-web.zip && zip -q -r ../ludo-game-web.zip index.html index.js index.wasm index.data)
echo "Done: web/ludo-game-web.zip"
