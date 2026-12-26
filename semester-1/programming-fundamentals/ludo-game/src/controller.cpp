#include <cmath>
#include "config.h"
#include "state.h"
#include "rules.h"
#include "ai.h"
#include "sound.h"
#include "savegame.h"
#include "draw_helpers.h"
#include "board_view.h"
#include "controller.h"

// A button was pressed: make a click sound and report it.
static bool pressed(int id, float mx, float my)
{
    if (!hit(id, mx, my)) return false;
    playSound(SND_CLICK);
    return true;
}

void handleClick(float mx, float my)
{
    int legal[4];
    if (state == 0)
    {
        if (pressed(14, mx, my)) toggleSound();
        for (int i = 0; i < 3; i++) if (pressed(i, mx, my)) { menuPlayers = i + 2; if (menuHumans > menuPlayers) menuHumans = menuPlayers; }
        for (int i = 0; i <= menuPlayers; i++) if (pressed(3 + i, mx, my)) menuHumans = i;
        for (int i = 0; i < 4; i++) if (menuHumans > 0 && pressed(16 + i, mx, my)) menuColor = i;
        if (saveExists && pressed(13, mx, my) && !loadGame()) clearSave();     // continue the saved game
        if (pressed(8, mx, my)) startGame(menuPlayers, menuHumans, menuColor);
    }
    else if (state == 2)
    {
        if (pressed(9, mx, my)) startGame(numPlayers, menuHumans, menuColor);
        if (pressed(10, mx, my)) state = 0;
        if (pressed(11, mx, my)) platformQuit();
    }
    else
    {
        if (pressed(12, mx, my)) { state = 0; return; }
        if (pressed(15, mx, my)) { toggleSound(); return; }
        if (isCpu[active]) return;
        if (!hasRolled)                                          // click on the dice rolls it
        {
            if (mx >= DICE_X && mx <= DICE_X + DICE_SIZE && my >= DICE_Y && my <= DICE_Y + DICE_SIZE) rollDice();
            return;
        }
        int n = legalMoves(active, diceValue, legal), best = -1;
        float bestDist = 1e9f;
        if (n == 0 && waited() > 0.4f) endTurn(diceValue == 6);
        for (int i = 0; i < n; i++)                              // nearest legal token under the mouse
        {
            int s = active * 4 + legal[i];
            float d = std::sqrt((mx - spotX[s]) * (mx - spotX[s]) + (my - spotY[s]) * (my - spotY[s]));
            if (d <= spotR[s] + 6 && d < bestDist) { bestDist = d; best = legal[i]; }
        }
        if (best >= 0) moveToken(best);
    }
}

void handleSpace()
{
    if (state == 1 && !isCpu[active] && !hasRolled) rollDice();
}

void update()                               // computer turns, automatic moves and skipped turns
{
    if (state != 1) return;
    int legal[4], n = hasRolled ? legalMoves(active, diceValue, legal) : 0;
    float wait = waited();

    if (isCpu[active])
    {
        if (wait < AI_DELAY) return;
        if (!hasRolled) rollDice();
        else if (n == 0) endTurn(diceValue == 6);
        else moveToken(chooseAI(legal, n));
    }
    else if (hasRolled && n == 0 && wait > 1.0f) endTurn(diceValue == 6);
    else if (hasRolled && n > 0 && autoChoice(legal, n) >= 0 && wait > 0.7f) moveToken(autoChoice(legal, n));
}
