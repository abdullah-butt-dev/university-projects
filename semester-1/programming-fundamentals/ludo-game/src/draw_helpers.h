// draw_helpers.h - reusable drawing pieces (shapes, buttons, tokens, dice) built on gfx.h.
#pragma once
#include <string>
#include "config.h"

Color mix(Color a, Color b, float t);
void rect(float x, float y, float w, float h, Color fill, Color line = CLEAR, float th = 0);
void circle(float cx, float cy, float r, Color fill, Color line = CLEAR, float th = 0);
void roundRect(float x, float y, float w, float h, float r, Color fill, Color line = CLEAR, float th = 0);
void star(float cx, float cy, float R, Color fill, Color line);
void text(const std::string &s, float x, float y, int size, Color c, int align = 0, bool bold = false);
void shadowText(const std::string &s, float x, float y, int size, Color c, int align = 1);
void logo(float cx, float y, int size, float bob);          // "LUDO" in the four player colors
bool hit(int id, float mx, float my);                       // is the point inside button id?
void button(int id, const std::string &label, Color fill, Color textColor, int size, bool enabled = true);
void token(float cx, float cy, float r, Color color, bool inPlay);
void drawDice(float x, float y, int value, bool glow);
void crown(float cx, float cy, float s);
