// state.h - all game data lives here as global variables and arrays.
#pragma once
#include <string>

extern int state;                                  // 0 menu, 1 playing, 2 game over
extern int menuPlayers, menuHumans, menuColor;     // choices on the menu screen
extern int numPlayers, active, diceValue, winner, turns;
extern int seat[4];                                // board corner of each player (0 Red, 1 Green, 2 Yellow, 3 Blue)
extern int tokens[4][4];                           // progress of every token
extern int captures[4];                            // captures made by each player
extern bool isCpu[4], hasRolled;
extern bool soundOn, saveExists;                   // settings and "a saved game exists"
extern std::string message;                        // status line shown in the side panel

void restartClock();                               // remember the time of the last action
float waited();                                    // seconds since the last action
