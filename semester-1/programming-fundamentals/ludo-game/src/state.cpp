#include "state.h"
#include "gfx.h"

int state = 0;
int menuPlayers = 4, menuHumans = 1, menuColor = 0;
int numPlayers = 0, active = 0, diceValue = 0, winner = 0, turns = 0;
int seat[4], tokens[4][4], captures[4];
bool isCpu[4], hasRolled = false;
bool soundOn = true, saveExists = false;
std::string message;

static double lastAction = 0;

void restartClock() { lastAction = platformTime(); }
float waited() { return (float)(platformTime() - lastAction); }
