// ============================================================================
//  LUDO GAME - Programming Fundamentals project
//  C++ using only global variables, arrays and functions (no classes, no OOP).
//
//  config.*        constants and fixed tables
//  state.*         all game data (arrays and variables)
//  rules.*         moves, captures, turns
//  ai.*            computer player
//  draw_helpers.*  shapes, buttons, tokens, dice
//  board_view.*    board drawing and token positions
//  screens.*       menu, game and game-over screens
//  controller.*    mouse/keyboard input and turn flow
//  gfx.h           graphics interface; platform_sfml.cpp (desktop) or
//                  platform_sdl.cpp (WebAssembly) implements it
// ============================================================================
#include <cstdlib>
#include <ctime>
#include "config.h"
#include "state.h"
#include "controller.h"
#include "screens.h"

void frame()                                // one pass of the main loop: input, update, draw
{
    int e;
    while ((e = platformPollEvent()) != EV_NONE)
    {
        if (e == EV_QUIT) platformQuit();
        else if (e == EV_ESCAPE) { if (state == 0) platformQuit(); else state = 0; }
        else if (e == EV_SPACE) handleSpace();
        else if (e == EV_CLICK) handleClick(evX, evY);
    }
    update();

    gfxClear(DARK);
    if (state == 0) drawMenu();
    else if (state == 1) drawGame();
    else drawGameOver();
    gfxPresent();
}

int main()
{
    srand((unsigned)time(0));
    if (!platformInit("Ludo Game")) return 1;
    platformRun(frame);
    return 0;
}
