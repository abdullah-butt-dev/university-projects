// config.h - constants, layout variables and fixed tables shared by every module.
#pragma once
#include "gfx.h"

#ifndef AI_DELAY
#define AI_DELAY 0.7f                       // seconds the computer "thinks" per action
#endif

// The drawing area is 1050 x 700 (landscape) or 700 x 1050 (portrait, e.g. a phone held upright).
// setLayout() switches between the two; all positions that differ are variables below.
extern float W, H;
extern bool portrait;
extern int BX, BY;                          // top-left corner of the board
extern float DICE_X, goY;                   // dice position; vertical shift of the game-over card
extern float DICE_Y;
const float DICE_SIZE = 94;

const int CELL = 36;                        // board cell size
const int FINISHED = 56;                    // token progress: -1 yard, 0..50 track, 51..55 lane, 56 home
const float PI = 3.14159265f;

const Color COLORS[4] = {RGB(220, 50, 50), RGB(40, 170, 80), RGB(245, 200, 40), RGB(50, 110, 220)};
const char *const NAMES[4] = {"Red", "Green", "Yellow", "Blue"};
const Color SOFT = RGB(200, 205, 225), GOLD = RGB(255, 200, 60), DARK = RGB(28, 30, 48);
const Color WHITE = RGB(255, 255, 255), BLACK = RGB(0, 0, 0), CLEAR = RGBA(0, 0, 0, 0);

extern const int START[4];                  // track index where each seat enters the board
extern const int YX[4], YY[4];              // yard corner (in cells) of each seat
extern const int TRACK[52][2];              // the 52 shared cells {row, col}
extern const int PIP[7];                    // dice dots as bit masks of a 3x3 grid

// Buttons {x, y, w, h}. 0-2 player count, 3-7 humans, 8 start, 9 restart, 10 menu, 11 exit,
// 12 in-game menu, 13 continue, 14 sound (menu), 15 sound (game), 16-19 color choice
extern float BTN[20][4];

void setLayout(bool p);                     // portrait or landscape
void applyLayout();                         // recompute button positions
