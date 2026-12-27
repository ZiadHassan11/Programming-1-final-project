#ifndef GAME_H
#define GAME_H

#include "types.h"
void playGame(Game *g);
int undoMove(Game *g);
int redoMove(Game *g);
int restartGame(Game *g);
#endif
