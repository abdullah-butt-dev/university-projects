// board_view.h - drawing of the board and the token positions.
#pragma once

extern float spotX[16], spotY[16], spotR[16];      // where each token is drawn (index = player * 4 + token)
extern bool spotIn[16];                            // true = on the board, false = still in the yard

void drawBoard();
void computeSpots();
