// savegame.h - automatic save of the running game, so it can be continued later.
#pragma once

void saveGame();                                   // called at the start of every turn
bool loadGame();                                   // restore the saved game; false if it is missing or damaged
void clearSave();                                  // remove the save (finished game)
void checkSave();                                  // sets saveExists when a valid save is stored
void loadSettings();                               // sound on / off
void saveSettings();
