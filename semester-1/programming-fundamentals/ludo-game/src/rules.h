// rules.h - board rules: moves, captures, turns and starting a game.
#pragma once

int trackIndex(int s, int progress);               // shared-track cell of a token
bool isSafe(int idx);                              // start squares and star squares
void cellOf(int s, int progress, int &row, int &col);
int legalMoves(int p, int v, int out[]);           // tokens that may move, returns how many
int autoChoice(int legal[], int n);                // the only sensible move, or -1 if the player must choose
void endTurn(bool extra);
void rollDice();
void moveToken(int t);
int seatFor(int count, int color, int i);          // board corner of the i-th player
void startGame(int count, int humans, int color);
