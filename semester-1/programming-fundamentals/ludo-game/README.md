# Ludo Game

A complete 2 to 4 player Ludo board game written in C++ for a Programming Fundamentals course.
It uses **only global variables, arrays and functions** (no classes, no OOP), split into small modules.

- Play online: https://abdullah-butt-dev.itch.io/ludo-game
- Project report: [docs/Ludo_Project_Report.pdf](docs/Ludo_Project_Report.pdf)

## Features
- 2, 3 or 4 players, 0 to 4 of them human, the rest played by the computer
- Computer player that captures, finishes tokens, avoids danger and prefers safe squares
- Safe star squares and start squares, captures, extra turn on a 6 or a capture
- Automatic move when there is only one possible move
- Resizable window; desktop (SFML) and browser (WebAssembly) versions from the same code

## Controls
Click the dice (or press Space), then click a glowing token. ESC or the Menu button returns to the main menu.

## Project layout
```
src/main.cpp            main loop
src/config.*            constants and fixed tables (board path, colors, buttons)
src/state.*             all game data (global arrays and variables)
src/rules.*             moves, captures, turns
src/ai.*                computer player
src/controller.*        mouse/keyboard input and turn flow
src/draw_helpers.*      shapes, buttons, tokens, dice
src/board_view.*        board drawing and token positions
src/screens.*           menu, game and game-over screens
src/gfx.h               graphics interface used by the game
src/platform_sfml.cpp   desktop back-end (SFML)
src/platform_sdl.cpp    SDL2 back-end (used for WebAssembly)
tests/sim.cpp           plays 1,200 computer games to check the rules
web/                    WebAssembly page template and build script
docs/                   report (PDF), screenshots, report generator
assets/                 font
third_party/            stb_truetype.h (public domain font renderer)
```

## Desktop build (SFML)
```bash
# Ubuntu/Debian: sudo apt install g++ cmake libsfml-dev      macOS: brew install cmake sfml
cmake -S . -B build
cmake --build build
./build/LudoGame          # run from this folder so assets/ is found
```
Windows: install MSYS2 and run `pacman -S mingw-w64-ucrt-x86_64-{gcc,cmake,sfml}`, then use the same commands in the MSYS2 UCRT terminal.

## Run the rule tests (no window needed)
```bash
cmake --build build --target ludo_tests && ./build/ludo_tests
```

## Web build (WebAssembly)
1. Install the Emscripten SDK: https://emscripten.org/docs/getting_started/downloads.html
   (`git clone https://github.com/emscripten-core/emsdk.git`, then `./emsdk install latest`, `./emsdk activate latest`, `source ./emsdk_env.sh`)
2. From this folder run `./web/build_web.sh`. It creates `web/build/` and `web/ludo-game-web.zip`.
3. Test locally: `cd web/build && python3 -m http.server 8000`, then open http://localhost:8000
4. Upload `web/ludo-game-web.zip` to itch.io (kind of project: HTML).
