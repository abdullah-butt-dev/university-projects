@echo off
rem Builds the WebAssembly version of the game (Windows).
rem Output: web\build\ and web\ludo-game-web.zip (for itch.io).
rem Run it after activating Emscripten (see README: "Build the web version").
cd /d "%~dp0.."
where emcc >nul 2>nul
if errorlevel 1 (
    echo emcc not found. Activate Emscripten first: run emsdk_env.bat or emsdk_env.ps1 from the emsdk folder.
    exit /b 1
)
if not exist web\build mkdir web\build
call emcc src\main.cpp src\config.cpp src\state.cpp src\rules.cpp src\ai.cpp src\draw_helpers.cpp src\board_view.cpp src\screens.cpp src\controller.cpp src\sound.cpp src\savegame.cpp src\storage.cpp src\platform_sdl.cpp -std=c++17 -O2 -sUSE_SDL=2 -sALLOW_MEMORY_GROWTH=1 -sMINIFY_HTML=0 --preload-file assets --shell-file web\shell.html -o web\build\index.html
if errorlevel 1 exit /b 1
powershell -NoProfile -Command "Compress-Archive -Path web\build\index.html,web\build\index.js,web\build\index.wasm,web\build\index.data -DestinationPath web\ludo-game-web.zip -Force"
echo Done: web\ludo-game-web.zip
