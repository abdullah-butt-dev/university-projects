#include <cstdio>
#include <cstdlib>
#include <cstring>
#include "config.h"
#include "state.h"
#include "rules.h"
#include "savegame.h"

// The save is one line of numbers:  LUDO1 players active rolls humans color  then per player: seat cpu captures,  then 16 token values.
void saveGame()
{
    if (state != 1) return;
    char b[512];
    int len = snprintf(b, sizeof(b), "LUDO1 %d %d %d %d %d", numPlayers, active, turns, menuHumans, menuColor);
    for (int p = 0; p < 4; p++) len += snprintf(b + len, sizeof(b) - len, " %d %d %d", seat[p], isCpu[p] ? 1 : 0, captures[p]);
    for (int p = 0; p < 4; p++)
        for (int t = 0; t < 4; t++) len += snprintf(b + len, sizeof(b) - len, " %d", tokens[p][t]);
    platformStore("save", b);
    if (!saveExists) { saveExists = true; applyLayout(); }
}

bool loadGame()
{
    char b[512];
    if (!platformLoad("save", b, sizeof(b)) || strncmp(b, "LUDO1", 5) != 0) return false;
    int v[40], n = 0;
    char *p = b + 5;
    while (n < 40) { char *e; long x = strtol(p, &e, 10); if (e == p) break; v[n++] = (int)x; p = e; }
    if (n != 5 + 12 + 16) return false;

    int count = v[0];
    if (count < 2 || count > 4 || v[1] < 0 || v[1] >= count || v[3] < 0 || v[3] > count || v[4] < 0 || v[4] > 3) return false;
    for (int i = 0; i < 12; i += 3) if (v[5 + i] < 0 || v[5 + i] > 3) return false;
    for (int i = 0; i < 16; i++) if (v[17 + i] < -1 || v[17 + i] > FINISHED) return false;

    numPlayers = count; active = v[1]; turns = v[2]; menuHumans = v[3]; menuColor = v[4]; menuPlayers = count;
    for (int q = 0; q < 4; q++) { seat[q] = v[5 + q * 3]; isCpu[q] = v[6 + q * 3] != 0; captures[q] = v[7 + q * 3]; }
    for (int q = 0; q < 4; q++) for (int t = 0; t < 4; t++) tokens[q][t] = v[17 + q * 4 + t];
    hasRolled = false; diceValue = 0; state = 1;
    message = "Game restored";
    restartClock();
    return true;
}

void clearSave()
{
    platformStore("save", "");
    if (saveExists) { saveExists = false; applyLayout(); }
}

void checkSave()
{
    char b[512];
    saveExists = platformLoad("save", b, sizeof(b)) && strncmp(b, "LUDO1", 5) == 0;
    applyLayout();
}

void loadSettings()
{
    char b[16];
    if (platformLoad("sound", b, sizeof(b))) soundOn = b[0] != '0';
}

void saveSettings() { platformStore("sound", soundOn ? "1" : "0"); }
