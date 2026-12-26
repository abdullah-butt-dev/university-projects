#include <cstdlib>
#include <string>
#include "config.h"
#include "state.h"
#include "rules.h"
#include "sound.h"
#include "savegame.h"

int trackIndex(int s, int progress) { return (START[s] + progress) % 52; }
bool isSafe(int idx) { return idx % 13 == 0 || idx % 13 == 8; }

// Row and column of the cell a seat's token stands on (progress 0..56).
void cellOf(int s, int progress, int &row, int &col)
{
    if (progress <= 50) { row = TRACK[trackIndex(s, progress)][0]; col = TRACK[trackIndex(s, progress)][1]; return; }
    int i = progress - 51;
    if (s == 0) { row = 7;      col = 1 + i; }
    if (s == 1) { row = 1 + i;  col = 7; }
    if (s == 2) { row = 7;      col = 13 - i; }
    if (s == 3) { row = 13 - i; col = 7; }
}

// Tokens that may move with this dice value. Returns how many were found.
int legalMoves(int p, int v, int out[])
{
    int n = 0;
    for (int t = 0; t < 4; t++)
    {
        int pr = tokens[p][t];
        if (pr == FINISHED) continue;
        if (pr == -1) { if (v == 6) out[n++] = t; }
        else if (pr + v <= FINISHED) out[n++] = t;
    }
    return n;
}

// If every movable token is in the same spot there is nothing to choose: return it, else -1.
int autoChoice(int legal[], int n)
{
    if (n == 0) return -1;
    for (int i = 1; i < n; i++)
        if (tokens[active][legal[i]] != tokens[active][legal[0]]) return -1;
    return legal[0];
}

void endTurn(bool extra)
{
    hasRolled = false;
    diceValue = 0;
    if (!extra) active = (active + 1) % numPlayers;
    message = std::string(NAMES[seat[active]]) + (extra ? " gets another turn!" : "'s turn");
    restartClock();
    saveGame();                                     // autosave, so the game can be continued later
}

void rollDice()
{
    int legal[4];
    diceValue = rand() % 6 + 1;
    hasRolled = true;
    turns++;
    playSound(SND_ROLL);
    message = std::string(NAMES[seat[active]]) + " rolled " + std::to_string(diceValue);
    if (legalMoves(active, diceValue, legal) == 0) message += " - no move possible";
    restartClock();
}

void moveToken(int t)
{
    int now = tokens[active][t] == -1 ? 0 : tokens[active][t] + diceValue;
    bool captured = false;
    tokens[active][t] = now;

    if (now <= 50 && !isSafe(trackIndex(seat[active], now)))          // capture enemies on this cell
        for (int p = 0; p < numPlayers; p++)
            for (int k = 0; k < 4; k++)
            {
                int e = tokens[p][k];
                if (p != active && e >= 0 && e <= 50 && trackIndex(seat[p], e) == trackIndex(seat[active], now))
                { tokens[p][k] = -1; captured = true; captures[active]++; }
            }

    bool won = true;
    for (int k = 0; k < 4; k++) if (tokens[active][k] != FINISHED) won = false;
    if (won) { winner = active; state = 2; playSound(SND_WIN); clearSave(); return; }
    playSound(captured ? SND_CAPTURE : now == FINISHED ? SND_HOME : SND_MOVE);
    endTurn(diceValue == 6 || captured);
}

// Board corner of the i-th player. The first player has the chosen color, the others follow clockwise;
// with two players the second one sits on the opposite corner.
int seatFor(int count, int color, int i) { return (color + (count == 2 ? i * 2 : i)) % 4; }

void startGame(int count, int humans, int color)
{
    numPlayers = count;
    for (int p = 0; p < count; p++)
    {
        seat[p] = seatFor(count, color, p);
        isCpu[p] = p >= humans;
        captures[p] = 0;
        for (int t = 0; t < 4; t++) tokens[p][t] = -1;
    }
    active = 0; turns = 0; diceValue = 0; hasRolled = false; state = 1;
    menuPlayers = count; menuHumans = humans; menuColor = color;
    message = "Roll the dice";
    restartClock();
    saveGame();
}
