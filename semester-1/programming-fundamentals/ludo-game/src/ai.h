// ai.h - the computer player.
#pragma once

int threat(int idx, int except);                   // enemy tokens that could land on this track cell next turn
int chooseAI(int legal[], int n);                  // best token to move for the active computer player
