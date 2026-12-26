#include <cctype>
#include <cmath>
#include <string>
#include "config.h"
#include "state.h"
#include "rules.h"
#include "draw_helpers.h"
#include "board_view.h"
#include "screens.h"

// ---------------------------------------------------------------- main menu
void drawMenu()
{
    float t = (float)platformTime();
    gfxGradient(RGB(24, 28, 62), RGB(70, 36, 96));
    if (!portrait)
        for (int i = 0; i < 4; i++)                              // floating tokens on both sides
        {
            token(105 + std::sin(t + i) * 8, 250 + i * 105 + std::sin(t * 1.5f + i) * 10, 34, COLORS[i], true);
            token(945 - std::sin(t + i) * 8, 250 + (3 - i) * 105 + std::sin(t * 1.5f + i + 2) * 10, 34, COLORS[i], true);
        }
    logo(W / 2, portrait ? 40 : 22, 100, 6);
    text("Roll the dice. Race your tokens home.", W / 2, portrait ? 165 : 140, 19, SOFT, 1);

    if (portrait) roundRect(30, 205, 640, 680, 26, RGBA(255, 255, 255, 20), RGBA(255, 255, 255, 55), 2);
    else          roundRect(190, 178, 670, 468, 26, RGBA(255, 255, 255, 20), RGBA(255, 255, 255, 55), 2);

    text("TOTAL PLAYERS", W / 2, portrait ? 232 : 192, 15, SOFT, 1, true);
    for (int i = 0; i < 3; i++)
        button(i, std::to_string(i + 2) + " Players", menuPlayers == i + 2 ? GOLD : RGBA(255, 255, 255, 28),
               menuPlayers == i + 2 ? DARK : WHITE, 18);

    text("HUMAN PLAYERS  (the rest are computer)", W / 2, portrait ? 345 : 282, 15, SOFT, 1, true);
    for (int i = 0; i < 5; i++)
        button(3 + i, std::to_string(i), menuHumans == i ? GOLD : RGBA(255, 255, 255, 28),
               menuHumans == i ? DARK : WHITE, 24, i <= menuPlayers);

    text("YOUR COLOR", W / 2, portrait ? 458 : 368, 15, SOFT, 1, true);
    for (int i = 0; i < 4; i++)                                  // choose the color of the first human player
    {
        bool on = menuColor == i, enabled = menuHumans > 0;
        button(16 + i, "", on ? GOLD : RGBA(255, 255, 255, 28), WHITE, 18, enabled);
        float x = BTN[16 + i][0], y = BTN[16 + i][1], h = BTN[16 + i][3];
        token(x + 30, y + h / 2, 15, enabled ? COLORS[i] : mix(COLORS[i], BLACK, 0.6f), true);
        text(NAMES[i], x + 54, y + h / 2 - 11, 17, !enabled ? RGBA(255, 255, 255, 60) : on ? DARK : WHITE, 0, true);
    }

    float sy = portrait ? 578 : 460, sh = portrait ? 70 : 60;
    for (int i = 0; i < menuPlayers; i++)                        // who plays which color
    {
        int s = seatFor(menuPlayers, menuColor, i);
        float x = W / 2 - menuPlayers * 70 + i * 140 + 5;
        roundRect(x, sy, 130, sh, 14, RGBA(0, 0, 0, 60), COLORS[s], 2);
        token(x + 30, sy + sh / 2, 16, COLORS[s], true);
        text(NAMES[s], x + 56, sy + sh / 2 - 21, 16, WHITE, 0, true);
        text(i < menuHumans ? "Human" : "CPU", x + 56, sy + sh / 2 + 2, 14, i < menuHumans ? GOLD : SOFT, 0);
    }

    float pulse = 0.5f + 0.5f * std::sin(t * 4);
    roundRect(BTN[8][0] - 6, BTN[8][1] - 2, BTN[8][2] + 12, BTN[8][3] + 12, 20, RGBA(60, 220, 130, 30 + 50 * pulse));
    button(8, saveExists ? "NEW GAME" : "START GAME", RGB(40, 170, 100), WHITE, 24);
    if (saveExists) button(13, "CONTINUE", RGB(55, 105, 175), WHITE, 24);

    button(14, soundOn ? "Sound: On" : "Sound: Off", RGBA(255, 255, 255, 28), WHITE, 15);
    text("ESC to exit", W / 2, portrait ? 910 : 664, 14, RGB(150, 155, 180), 1);
}

// ---------------------------------------------------------------- game screen
// One card per player: name, human/CPU and the four tokens (pale = yard, solid = on board, star = home).
static void playerCard(int i, float x, float y, float w)
{
    Color pc = COLORS[seat[i]];
    roundRect(x, y, w, 48, 14, RGBA(255, 255, 255, i == active ? 34 : 14), i == active ? pc : CLEAR, 2);
    rect(x + 10, y + 10, 5, 28, pc);
    text(NAMES[seat[i]], x + 20, y + 5, 17, pc, 0, true);
    text(isCpu[i] ? "CPU" : "Human", x + 20, y + 27, 12, SOFT, 0);
    for (int k = 0; k < 4; k++)
    {
        float tx = x + w - 170 + k * 40;
        if (tokens[i][k] == FINISHED) star(tx, y + 24, 14, GOLD, RGB(180, 120, 20));
        else token(tx, y + 24, 11, pc, tokens[i][k] >= 0);
    }
}

static void drawPanel()
{
    int p = active, legal[4], n = hasRolled ? legalMoves(p, diceValue, legal) : 0;
    float t = (float)platformTime();
    Color c = COLORS[seat[p]];
    std::string hint = isCpu[p] ? "Computer is playing..." : !hasRolled ? "Tap or click the dice (or press Space)"
                     : n == 0 ? "No move possible" : autoChoice(legal, n) >= 0 ? "Moving automatically..." : "Tap a glowing token";
    Color ring = RGBA(255, 255, 255, 60 + 120 * (0.5f + 0.5f * std::sin(t * 4)));

    if (!portrait)
    {
        float cx = 837;
        roundRect(655, 40, 365, 620, 24, RGBA(255, 255, 255, 18), RGBA(255, 255, 255, 45), 2);
        logo(cx, 50, 34, 2);
        roundRect(680, 112, 315, 62, 16, mix(c, DARK, 0.15f), ring, 3);
        token(716, 143, 18, c, true);
        text(NAMES[seat[p]], 748, 124, 24, WHITE, 0, true);
        text(isCpu[p] ? "Computer" : "Human", 979, 134, 15, RGBA(255, 255, 255, 210), 2);
        drawDice(DICE_X, DICE_Y, diceValue, !isCpu[p] && !hasRolled);
        text(message, cx, 318, 16, WHITE, 1, true);
        text(hint, cx, 346, 14, SOFT, 1);
        for (int i = 0; i < numPlayers; i++) playerCard(i, 680, 385 + i * 54, 315);
        text("pale = yard   solid = on board   star = home", cx, 598, 11, RGB(150, 155, 180), 1);
    }
    else
    {
        roundRect(30, 592, 640, 440, 24, RGBA(255, 255, 255, 18), RGBA(255, 255, 255, 45), 2);
        roundRect(50, 608, 600, 56, 16, mix(c, DARK, 0.15f), ring, 3);
        token(86, 636, 17, c, true);
        text(NAMES[seat[p]], 116, 618, 24, WHITE, 0, true);
        text(isCpu[p] ? "Computer" : "Human", 632, 628, 15, RGBA(255, 255, 255, 210), 2);
        drawDice(DICE_X, DICE_Y, diceValue, !isCpu[p] && !hasRolled);
        text(message, 185, 706, 17, WHITE, 0, true);
        text(hint, 185, 738, 14, SOFT, 0);
        for (int i = 0; i < numPlayers; i++) playerCard(i, 50 + (i % 2) * 310, 806 + (i / 2) * 56, 290);
        text("pale = yard   solid = on board   star = home", W / 2, 936, 11, RGB(150, 155, 180), 1);
    }
    button(12, "Menu (ESC)", RGBA(255, 255, 255, 30), WHITE, 15);
    button(15, soundOn ? "Sound: On" : "Sound: Off", RGBA(255, 255, 255, 30), WHITE, 15);
}

void drawGame()
{
    gfxGradient(RGB(22, 26, 48), RGB(46, 32, 76));
    rect(BX + 7, BY + 9, CELL * 15, CELL * 15, RGBA(0, 0, 0, 90));
    drawBoard();
    computeSpots();

    for (int k = 0; k < numPlayers; k++)                         // active player is drawn last (on top)
    {
        int p = (active + 1 + k) % numPlayers;
        for (int t = 0; t < 4; t++) token(spotX[p * 4 + t], spotY[p * 4 + t], spotR[p * 4 + t], COLORS[seat[p]], spotIn[p * 4 + t]);
    }
    int legal[4], n = (hasRolled && !isCpu[active]) ? legalMoves(active, diceValue, legal) : 0;
    float pulse = 0.5f + 0.5f * std::sin((float)platformTime() * 7);
    for (int i = 0; i < n; i++)                                  // glow around tokens that can move
    {
        int s = active * 4 + legal[i];
        float gr = spotR[s] + 4 + pulse * 3;
        circle(spotX[s], spotY[s], gr, CLEAR, RGBA(30, 30, 45, 200), 6);
        circle(spotX[s], spotY[s], gr, RGBA(255, 255, 255, 40 + 40 * pulse), WHITE, 3);
    }
    drawPanel();
}

// ---------------------------------------------------------------- game over
void drawGameOver()
{
    float t = (float)platformTime(), oy = goY;
    Color c = COLORS[seat[winner]];
    gfxGradient(mix(c, DARK, 0.75f), RGB(18, 18, 32));

    for (int i = 0; i < 90; i++)                                 // falling confetti (position depends only on time)
    {
        Color cc[6] = {COLORS[0], COLORS[1], COLORS[2], COLORS[3], GOLD, WHITE};
        float w = 7 + i % 4 * 2, px = std::fmod(i * 113.0f + 30 * std::sin(t + i), W);
        float py = std::fmod(i * 57.0f + t * (60 + i % 5 * 25), H + 30) - 15, a = (t * 120 + i * 40) * PI / 180;
        float lx[4] = {-4, w - 4, w - 4, -4}, ly[4] = {-6, -6, 6, 6}, p[8];
        for (int k = 0; k < 4; k++)
        {
            p[k * 2] = px + lx[k] * std::cos(a) - ly[k] * std::sin(a);
            p[k * 2 + 1] = py + lx[k] * std::sin(a) + ly[k] * std::cos(a);
        }
        gfxPolygon(p, 4, cc[i % 6], CLEAR, 0);
    }

    roundRect(W / 2 - 290, 70 + oy, 580, 505, 32, RGBA(0, 0, 0, 150), c, 4);
    crown(W / 2, 148 + oy + std::sin(t * 3) * 4, 1.3f);
    circle(W / 2, 265 + oy, 64, RGBA(255, 255, 255, 30));
    token(W / 2, 265 + oy, 50, c, true);
    std::string name = NAMES[seat[winner]];
    for (size_t i = 0; i < name.size(); i++) name[i] = (char)toupper(name[i]);
    shadowText(name + " WINS!", W / 2, 335 + oy, 64, c);
    text("Congratulations!", W / 2, 415 + oy, 22, WHITE, 1);

    std::string stats = "Dice rolls: " + std::to_string(turns) + "      Captures:";
    for (int p = 0; p < numPlayers; p++) stats += std::string("  ") + NAMES[seat[p]] + " " + std::to_string(captures[p]);
    text(stats, W / 2, 458 + oy, 15, SOFT, 1);

    button(9, "Play Again", RGB(40, 170, 100), WHITE, 18);
    button(10, "Main Menu", RGB(55, 105, 175), WHITE, 18);
    button(11, "Exit", RGB(170, 70, 70), WHITE, 18);
}
