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
- Choose your color; sound effects with a Sound on/off setting
- Automatic save every turn, with a Continue button to restore the game after it was closed
- Works in portrait and landscape (phones held upright or sideways)
- Resizable window; desktop (SFML) and browser (WebAssembly) versions from the same code

## Controls
Click or tap the dice (or press Space), then click or tap a glowing token. ESC or the Menu button returns to the main menu (your game is saved; use Continue to return to it). The Sound button switches sound on or off.

The saved game and the sound setting are stored in `ludo_save.txt` and `ludo_sound.txt` next to the program (on the web, in the browser's local storage).

## 1. Run the desktop version

### Windows (MSYS2)
1. Install MSYS2 from https://www.msys2.org
2. Open **MSYS2 UCRT64** from the Start menu and install the tools (once):
   ```bash
   pacman -S --needed mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-cmake mingw-w64-ucrt-x86_64-ninja mingw-w64-ucrt-x86_64-sfml
   ```
3. Go to this folder (example path) and build and run:
   ```bash
   cd /c/Users/YourName/Downloads/ludo-game
   cmake -S . -B build -G Ninja
   cmake --build build
   ./build/LudoGame.exe
   ```

### Linux (Ubuntu/Debian)
```bash
sudo apt install g++ cmake libsfml-dev        # includes the sound library
cmake -S . -B build
cmake --build build
./build/LudoGame
```

### macOS
```bash
brew install cmake sfml
cmake -S . -B build
cmake --build build
./build/LudoGame
```
Always start the game from this project folder so it can find `assets/`.

Optional rule test (no window needed): `cmake --build build --target ludo_tests` then run `./build/ludo_tests`.

## 2. Build the web version (WebAssembly)

Install the Emscripten SDK once, in a folder **next to** this project (not inside it):

**Windows (PowerShell)**
```powershell
git clone https://github.com/emscripten-core/emsdk.git
cd emsdk
.\emsdk install latest
.\emsdk activate latest
.\emsdk_env.ps1
cd ..\ludo-game
web\build_web.bat
```

**Linux / macOS**
```bash
git clone https://github.com/emscripten-core/emsdk.git
cd emsdk
./emsdk install latest
./emsdk activate latest
source ./emsdk_env.sh
cd ../ludo-game
./web/build_web.sh
```
Run the `emsdk_env` line again in every new terminal before building.
The build creates `web/build/` and the upload file `web/ludo-game-web.zip`.

Test it in your browser first:
```bash
cd web/build
python -m http.server 8000        # on Linux/macOS use python3
```
Open http://localhost:8000 and play. (Double-clicking index.html does not work.)

## 3. Project layout
```
src/main.cpp            main loop
src/config.*            constants and fixed tables (board path, colors, buttons)
src/state.*             all game data (global arrays and variables)
src/rules.*             moves, captures, turns
src/ai.*                computer player
src/controller.*        mouse/keyboard input and turn flow
src/sound.*             generated sound effects and the sound setting
src/savegame.*          autosave and restore of a running game
src/storage.cpp         save to a text file (desktop) or localStorage (browser)
src/draw_helpers.*      shapes, buttons, tokens, dice
src/board_view.*        board drawing and token positions
src/screens.*           menu, game and game-over screens
src/gfx.h               graphics interface used by the game
src/platform_sfml.cpp   desktop back-end (SFML)
src/platform_sdl.cpp    SDL2 back-end (used for WebAssembly)
tests/sim.cpp           plays 1,200 computer games to check the rules
web/                    page template and build scripts for WebAssembly
docs/                   report (PDF), screenshots, report generator
assets/                 font
third_party/            stb_truetype.h (public domain font renderer)
```
