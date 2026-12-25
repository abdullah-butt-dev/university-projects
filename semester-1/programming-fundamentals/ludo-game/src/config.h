// config.h - constants and fixed tables shared by every module.
#pragma once
#include "gfx.h"

#ifndef AI_DELAY
#define AI_DELAY 0.7f                       // seconds the computer "thinks" per action
#endif

const float W = 1050, H = 700;                     // fixed drawing area
const int CELL = 36, BX = 70, BY = 55;             // board cell size and top-left corner
const int FINISHED = 56;                           // token progress: -1 yard, 0..50 track, 51..55 lane, 56 home
const float PI = 3.14159265f;
const float DICE_X = 790, DICE_Y = 205, DICE_SIZE = 94;   // dice position (used for drawing AND clicking)

const Color COLORS[4] = {RGB(220, 50, 50), RGB(40, 170, 80), RGB(245, 200, 40), RGB(50, 110, 220)};
const char *const NAMES[4] = {"Red", "Green", "Yellow", "Blue"};
const Color SOFT = RGB(200, 205, 225), GOLD = RGB(255, 200, 60), DARK = RGB(28, 30, 48);
const Color WHITE = RGB(255, 255, 255), BLACK = RGB(0, 0, 0), CLEAR = RGBA(0, 0, 0, 0);

extern const int START[4];                         // track index where each seat enters the board
extern const int YX[4], YY[4];                     // yard corner (in cells) of each seat
extern const int TRACK[52][2];                     // the 52 shared cells {row, col}
extern const int PIP[7];                           // dice dots as bit masks of a 3x3 grid
extern const float BTN[13][4];                     // buttons {x, y, w, h}
