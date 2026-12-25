#include <cmath>
#include "draw_helpers.h"

Color mix(Color a, Color b, float t)
{
    return RGBA((int)(COL_R(a) + ((int)COL_R(b) - (int)COL_R(a)) * t), (int)(COL_G(a) + ((int)COL_G(b) - (int)COL_G(a)) * t),
                (int)(COL_B(a) + ((int)COL_B(b) - (int)COL_B(a)) * t), (int)(COL_A(a) + ((int)COL_A(b) - (int)COL_A(a)) * t));
}

void rect(float x, float y, float w, float h, Color fill, Color line, float th)
{
    float p[8] = {x, y, x + w, y, x + w, y + h, x, y + h};
    gfxPolygon(p, 4, fill, line, th);
}

void circle(float cx, float cy, float r, Color fill, Color line, float th) { gfxCircle(cx, cy, r, fill, line, th); }

void roundRect(float x, float y, float w, float h, float r, Color fill, Color line, float th)
{
    float p[56];                                    // 4 corners x 7 points
    for (int c = 0; c < 4; c++)
        for (int i = 0; i < 7; i++)
        {
            float a = (-90 + 90 * c + 15 * i) * PI / 180;
            float cx = (c < 2) ? x + w - r : x + r, cy = (c == 0 || c == 3) ? y + r : y + h - r;
            p[(c * 7 + i) * 2] = cx + r * std::cos(a);
            p[(c * 7 + i) * 2 + 1] = cy + r * std::sin(a);
        }
    gfxPolygon(p, 28, fill, line, th);
}

void star(float cx, float cy, float R, Color fill, Color line)
{
    float p[20];
    for (int i = 0; i < 10; i++)
    {
        float r = (i % 2 == 0) ? R : R * 0.42f, a = -PI / 2 + i * PI / 5;
        p[i * 2] = cx + r * std::cos(a);
        p[i * 2 + 1] = cy + r * std::sin(a);
    }
    gfxPolygon(p, 10, fill, line, 1.5f);
}

void text(const std::string &s, float x, float y, int size, Color c, int align, bool bold)
{
    gfxText(s.c_str(), x, y, size, c, align, bold);
}

void shadowText(const std::string &s, float x, float y, int size, Color c, int align)
{
    text(s, x + 2, y + 3, size, RGBA(0, 0, 0, 120), align, true);
    text(s, x, y, size, c, align, true);
}

void logo(float cx, float y, int size, float bob)
{
    const char *letters[4] = {"L", "U", "D", "O"};
    float t = (float)platformTime();
    for (int i = 0; i < 4; i++)
        shadowText(letters[i], cx + (i - 1.5f) * size * 0.8f, y + std::sin(t * 2 + i) * bob, size, COLORS[i]);
}

bool hit(int id, float mx, float my)
{
    return mx >= BTN[id][0] && mx <= BTN[id][0] + BTN[id][2] && my >= BTN[id][1] && my <= BTN[id][1] + BTN[id][3];
}

void button(int id, const std::string &label, Color fill, Color textColor, int size, bool enabled)
{
    float mx, my;
    platformMouse(&mx, &my);
    bool hover = enabled && hit(id, mx, my);
    float x = BTN[id][0], y = BTN[id][1], w = BTN[id][2], h = BTN[id][3];
    if (!enabled) { fill = RGBA(255, 255, 255, 10); textColor = RGBA(255, 255, 255, 60); }
    if (hover) fill = mix(fill, WHITE, 0.25f);
    roundRect(x, y + 4, w, h, 14, RGBA(0, 0, 0, 70));                            // soft shadow
    roundRect(x, y, w, h, 14, fill, RGBA(255, 255, 255, enabled ? 90 : 25), 2);
    text(label, x + w / 2, y + h / 2, size, textColor, 3, true);
}

void token(float cx, float cy, float r, Color color, bool inPlay)
{
    circle(cx + 2, cy + 3, r, RGBA(0, 0, 0, inPlay ? 90 : 40));
    if (inPlay)
    {
        circle(cx, cy, r, color, RGB(25, 28, 38), 3);
        circle(cx, cy, r * 0.42f, RGBA(255, 255, 255, 235));
    }
    else circle(cx, cy, r, mix(color, WHITE, 0.4f), mix(color, BLACK, 0.25f), 1.5f);
}

void drawDice(float x, float y, int value, bool glow)
{
    float t = (float)platformTime();
    if (glow) roundRect(x - 8, y - 8, 110, 110, 22, RGBA(255, 220, 90, 60 + 50 * std::sin(t * 6)));
    roundRect(x + 4, y + 6, 94, 94, 16, RGBA(0, 0, 0, 90));
    roundRect(x, y, 94, 94, 16, RGB(250, 250, 252), RGB(160, 165, 185), 3);
    for (int k = 0; k < 9; k++)
        if (PIP[value] >> k & 1) circle(x + 24 + (k % 3) * 23, y + 24 + (k / 3) * 23, 7.5f, RGB(30, 32, 44));
}

void crown(float cx, float cy, float s)
{
    Color dark = RGB(180, 120, 20);
    rect(cx - 32 * s, cy + 6 * s, 64 * s, 16 * s, GOLD, dark, 2);
    for (int i = -1; i <= 1; i++)
    {
        float R = 15 * s, tx = cx + i * 24 * s, ty = cy - (i == 0 ? 6 : 0) * s, sy = (i == 0) ? 1.6f : 1.3f;
        float p[6];                                 // triangle pointing up, stretched vertically
        for (int k = 0; k < 3; k++)
        {
            float a = k * 2 * PI / 3 - PI / 2;
            p[k * 2] = tx + R * std::cos(a);
            p[k * 2 + 1] = ty + R * std::sin(a) * sy;
        }
        gfxPolygon(p, 3, GOLD, dark, 2);
        circle(cx + i * 24 * s, cy - (i == 0 ? 32 : 22) * s, 5 * s, WHITE, dark, 2);
    }
}
