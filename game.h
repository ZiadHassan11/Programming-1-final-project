#ifndef GAME_H
#define GAME_H

#include "types.h"
int undoMove(Game *g);
int redoMove(Game *g);
int restartGame(Game *g);
void makeMove(Game *g, int column);
void playGame(Game *g);
#endif
