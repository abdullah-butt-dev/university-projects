#include <cctype>
#include <cmath>
#include <string>
#include "config.h"
#include "state.h"
#include "rules.h"
#include "draw_helpers.h"
#include "board_view.h"
#include "screens.h"

void drawMenu()
{
    float t = (float)platformTime();
    gfxGradient(RGB(24, 28, 62), RGB(70, 36, 96));
    for (int i = 0; i < 4; i++)                                  // floating tokens on both sides
    {
        token(105 + std::sin(t + i) * 8, 250 + i * 105 + std::sin(t * 1.5f + i) * 10, 34, COLORS[i], true);
        token(945 - std::sin(t + i) * 8, 250 + (3 - i) * 105 + std::sin(t * 1.5f + i + 2) * 10, 34, COLORS[i], true);
    }
    logo(W / 2, 28, 100, 6);
    text("Roll the dice. Race your tokens home.", W / 2, 148, 19, SOFT, 1);

    roundRect(190, 190, 670, 415, 26, RGBA(255, 255, 255, 20), RGBA(255, 255, 255, 55), 2);
    text("TOTAL PLAYERS", W / 2, 208, 15, SOFT, 1, true);
    for (int i = 0; i < 3; i++)
        button(i, std::to_string(i + 2) + " Players", menuPlayers == i + 2 ? GOLD : RGBA(255, 255, 255, 28),
               menuPlayers == i + 2 ? DARK : WHITE, 18);

    text("HUMAN PLAYERS  (the rest are computer)", W / 2, 318, 15, SOFT, 1, true);
    for (int i = 0; i < 5; i++)
        button(3 + i, std::to_string(i), menuHumans == i ? GOLD : RGBA(255, 255, 255, 28),
               menuHumans == i ? DARK : WHITE, 24, i <= menuPlayers);

    int seats[4] = {0, 1, 2, 3};
    if (menuPlayers == 2) seats[1] = 2;
    for (int i = 0; i < menuPlayers; i++)                        // who plays which color
    {
        float x = W / 2 - menuPlayers * 70 + i * 140 + 5;
        roundRect(x, 422, 130, 70, 14, RGBA(0, 0, 0, 60), COLORS[seats[i]], 2);
        token(x + 30, 457, 16, COLORS[seats[i]], true);
        text(NAMES[seats[i]], x + 56, 432, 16, WHITE, 0, true);
        text(i < menuHumans ? "Human" : "CPU", x + 56, 456, 14, i < menuHumans ? GOLD : SOFT, 0);
    }

    float pulse = 0.5f + 0.5f * std::sin(t * 4);
    roundRect(BTN[8][0] - 6, BTN[8][1] - 6 + 4, BTN[8][2] + 12, BTN[8][3] + 12, 20, RGBA(60, 220, 130, 30 + 50 * pulse));
    button(8, "START GAME", RGB(40, 170, 100), WHITE, 26);
    text("ESC to exit", W / 2, 650, 14, RGB(150, 155, 180), 1);
}

static void drawPanel()
{
    int p = active, legal[4], n = hasRolled ? legalMoves(p, diceValue, legal) : 0;
    float cx = 837, t = (float)platformTime();
    Color c = COLORS[seat[p]];

    roundRect(655, 40, 365, 620, 24, RGBA(255, 255, 255, 18), RGBA(255, 255, 255, 45), 2);
    logo(cx, 50, 34, 2);

    roundRect(680, 112, 315, 62, 16, mix(c, DARK, 0.15f), RGBA(255, 255, 255, 60 + 120 * (0.5f + 0.5f * std::sin(t * 4))), 3);
    token(716, 143, 18, c, true);
    text(NAMES[seat[p]], 748, 124, 24, WHITE, 0, true);
    text(isCpu[p] ? "Computer" : "Human", 995 - 16, 134, 15, RGBA(255, 255, 255, 210), 2);

    drawDice(DICE_X, DICE_Y, diceValue, !isCpu[p] && !hasRolled);
    text(message, cx, 318, 16, WHITE, 1, true);
    std::string hint = isCpu[p] ? "Computer is playing..." : !hasRolled ? "Click the dice (or press Space)"
                     : n == 0 ? "No move possible" : autoChoice(legal, n) >= 0 ? "Moving automatically..." : "Click a glowing token";
    text(hint, cx, 346, 14, SOFT, 1);

    for (int i = 0; i < numPlayers; i++)                          // one card per player
    {
        float y = 385 + i * 54;
        Color pc = COLORS[seat[i]];
        roundRect(680, y, 315, 48, 14, RGBA(255, 255, 255, i == active ? 34 : 14), i == active ? pc : CLEAR, 2);
        rect(680 + 10, y + 10, 5, 28, pc);
        text(NAMES[seat[i]], 700, y + 5, 17, pc, 0, true);
        text(isCpu[i] ? "CPU" : "Human", 700, y + 27, 12, SOFT, 0);
        for (int k = 0; k < 4; k++)                                // pale = yard, solid = on board, star = home
        {
            float tx = 810 + k * 40;
            if (tokens[i][k] == FINISHED) star(tx, y + 24, 14, GOLD, RGB(180, 120, 20));
            else token(tx, y + 24, 11, pc, tokens[i][k] >= 0);
        }
    }
    text("pale = yard   solid = on board   star = home", cx, 598, 11, RGB(150, 155, 180), 1);
    button(12, "Menu (ESC)", RGBA(255, 255, 255, 30), WHITE, 15);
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

void drawGameOver()
{
    float t = (float)platformTime();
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

    roundRect(235, 70, 580, 505, 32, RGBA(0, 0, 0, 150), c, 4);
    crown(W / 2, 148 + std::sin(t * 3) * 4, 1.3f);
    circle(W / 2, 265, 64, RGBA(255, 255, 255, 30));
    token(W / 2, 265, 50, c, true);
    std::string name = NAMES[seat[winner]];
    for (size_t i = 0; i < name.size(); i++) name[i] = (char)toupper(name[i]);
    shadowText(name + " WINS!", W / 2, 335, 64, c);
    text("Congratulations!", W / 2, 415, 22, WHITE, 1);

    std::string stats = "Dice rolls: " + std::to_string(turns) + "      Captures:";
    for (int p = 0; p < numPlayers; p++) stats += std::string("  ") + NAMES[seat[p]] + " " + std::to_string(captures[p]);
    text(stats, W / 2, 458, 15, SOFT, 1);

    button(9, "Play Again", RGB(40, 170, 100), WHITE, 18);
    button(10, "Main Menu", RGB(55, 105, 175), WHITE, 18);
    button(11, "Exit", RGB(170, 70, 70), WHITE, 18);
}
