#include <cmath>
#include "config.h"
#include "state.h"
#include "rules.h"
#include "draw_helpers.h"
#include "board_view.h"

float spotX[16], spotY[16], spotR[16];
bool spotIn[16];

static void cell(int r, int c, Color col) { rect(BX + c * CELL, BY + r * CELL, CELL, CELL, col, RGB(185, 185, 190), -1); }

void drawBoard()
{
    bool used[4] = {false, false, false, false};
    for (int p = 0; p < numPlayers; p++) used[seat[p]] = true;

    for (int r = 0; r < 15; r++) for (int c = 0; c < 15; c++) cell(r, c, WHITE);

    for (int s = 0; s < 4; s++)                                  // the four yards
    {
        float px = BX + YX[s] * CELL, py = BY + YY[s] * CELL;
        rect(px, py, CELL * 6, CELL * 6, COLORS[s], BLACK, 2);
        rect(px + CELL, py + CELL, CELL * 4, CELL * 4, RGB(250, 250, 250), RGB(40, 40, 40), 2);
        for (int t = 0; t < 4; t++)
            circle(px + CELL + (t % 2 + 1) * 48, py + CELL + (t / 2 + 1) * 48, 15, mix(COLORS[s], WHITE, 0.8f), mix(COLORS[s], WHITE, 0.45f), 2);
        if (!used[s]) rect(px, py, CELL * 6, CELL * 6, RGBA(20, 24, 34, 150));
    }

    for (int i = 1; i <= 5; i++)                                 // home lanes
    {
        cell(7, i, COLORS[0]); cell(i, 7, COLORS[1]); cell(7, 14 - i, COLORS[2]); cell(14 - i, 7, COLORS[3]);
    }

    int stars[4][3] = {{2, 6, 1}, {6, 12, 2}, {8, 2, 0}, {12, 8, 3}};   // safe star squares {row, col, color}
    for (int i = 0; i < 4; i++)
    {
        cell(stars[i][0], stars[i][1], COLORS[stars[i][2]]);
        star(BX + stars[i][1] * CELL + 18, BY + stars[i][0] * CELL + 18, 13, WHITE, RGB(50, 55, 70));
    }
    for (int s = 0; s < 4; s++)                                  // start squares
    {
        cell(TRACK[START[s]][0], TRACK[START[s]][1], COLORS[s]);
        circle(BX + TRACK[START[s]][1] * CELL + 18, BY + TRACK[START[s]][0] * CELL + 18, 9, WHITE, COLORS[s], 2);
    }

    float cx = BX + 7.5f * CELL, cy = BY + 7.5f * CELL;          // center triangles
    int corner[4][4] = {{-1,-1,1,-1}, {1,-1,1,1}, {1,1,-1,1}, {-1,1,-1,-1}};
    int tri[4] = {1, 2, 3, 0};
    for (int i = 0; i < 4; i++)
    {
        float p[6] = {cx + corner[i][0] * 54, cy + corner[i][1] * 54, cx + corner[i][2] * 54, cy + corner[i][3] * 54, cx, cy};
        gfxPolygon(p, 3, COLORS[tri[i]], CLEAR, 0);
    }
    rect(BX, BY, CELL * 15, CELL * 15, CLEAR, RGB(25, 25, 30), 3);
}

// Works out where every token is drawn. Tokens sharing a cell are fanned out so all stay visible.
void computeSpots()
{
    float bx[16], by[16];
    bool done[16];
    for (int i = 0; i < numPlayers * 4; i++)
    {
        int p = i / 4, t = i % 4, pr = tokens[p][t], row, col;
        done[i] = false;
        if (pr < 0) { bx[i] = BX + (YX[seat[p]] + 1) * CELL + (t % 2 + 1) * 48; by[i] = BY + (YY[seat[p]] + 1) * CELL + (t / 2 + 1) * 48; }
        else { cellOf(seat[p], pr, row, col); bx[i] = BX + col * CELL + 18; by[i] = BY + row * CELL + 18; }
        spotX[i] = bx[i]; spotY[i] = by[i]; spotIn[i] = pr >= 0; spotR[i] = pr >= 0 ? 15 : 12;
    }
    for (int i = 0; i < numPlayers * 4; i++)
    {
        if (done[i] || !spotIn[i]) continue;
        int group[16], g = 0;
        for (int j = i; j < numPlayers * 4; j++)
            if (!done[j] && spotIn[j] && bx[j] == bx[i] && by[j] == by[i]) group[g++] = j;
        for (int k = 0; k < g; k++)
        {
            done[group[k]] = true;
            if (g == 1) continue;
            float dx = (g == 2) ? k * 16 - 8 : (g <= 4) ? (k % 2) * 16 - 8 : 10 * std::cos(2 * PI * k / g);
            float dy = (g == 2) ? 0         : (g <= 4) ? (k / 2) * 16 - 8 : 10 * std::sin(2 * PI * k / g);
            spotX[group[k]] += dx; spotY[group[k]] += dy; spotR[group[k]] = g <= 4 ? 11 : 7.5f;
        }
    }
}
