// Minimal stand-in for the platform layer so the game logic can be tested without a window.
#include "gfx.h"
double platformTime() { return 0; }
void platformLoadSound(int, const short *, int) {}
void platformPlay(int) {}
void platformStore(const char *, const char *) {}
bool platformLoad(const char *, char *, int) { return false; }
