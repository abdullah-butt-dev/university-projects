// gfx.h - the small graphics/platform interface the game uses.
// The game code (rules, AI, screens) only calls these plain functions.
// Two interchangeable back-ends implement them:
//   platform_sfml.cpp : desktop build using SFML
//   platform_sdl.cpp  : SDL2 build, used for WebAssembly (browser / itch.io)
#pragma once

typedef unsigned int Color;                        // packed 0xRRGGBBAA
#define RGBA(r, g, b, a) ((Color)((((unsigned)(r) & 255u) << 24) | (((unsigned)(g) & 255u) << 16) | (((unsigned)(b) & 255u) << 8) | ((unsigned)(a) & 255u)))
#define RGB(r, g, b) RGBA(r, g, b, 255)
#define COL_R(c) (((c) >> 24) & 255u)
#define COL_G(c) (((c) >> 16) & 255u)
#define COL_B(c) (((c) >> 8) & 255u)
#define COL_A(c) ((c) & 255u)

// events returned by platformPollEvent()
enum { EV_NONE = 0, EV_QUIT, EV_ESCAPE, EV_SPACE, EV_CLICK };
extern float evX, evY;                             // click position in game coordinates (1050 x 700)

// window and main loop
bool platformInit(const char *title);
void platformRun(void (*frame)());                 // calls frame() again and again until quit
void platformQuit();
int platformPollEvent();
double platformTime();                             // seconds since start
void platformMouse(float *x, float *y);            // mouse position in game coordinates

// sound (mono, 22050 Hz, 16-bit samples) and small persistent storage (save game, settings)
void platformLoadSound(int id, const short *samples, int count);
void platformPlay(int id);
void platformStore(const char *key, const char *text);            // desktop: file, browser: localStorage
bool platformLoad(const char *key, char *buf, int cap);           // false if nothing stored

// drawing (all coordinates are in game coordinates)
void gfxClear(Color c);
void gfxPresent();
void gfxGradient(Color top, Color bottom);
// convex (or star shaped) polygon. xy = x0,y0,x1,y1,...  line width > 0 draws outside, < 0 inside
void gfxPolygon(const float *xy, int n, Color fill, Color line, float lineWidth);
void gfxCircle(float cx, float cy, float r, Color fill, Color line, float lineWidth);
// align: 0 left, 1 centered horizontally, 2 right, 3 centered both ways
void gfxText(const char *s, float x, float y, int size, Color c, int align, bool bold);
