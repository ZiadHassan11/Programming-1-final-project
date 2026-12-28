#ifndef GAME_H
#define GAME_H
#include "types.h"

int newGame(Game *g, int vsComputer);
int loadSavedGame(Game *g);
int playGame(Game *g); /* 1 = match finished, 0 = player quit */

void restartGame(Game *g);
void makeMove(Game *g, int column);
int undoMove(Game *g);
int redoMove(Game *g);
int computerColumn(Game *g);
void recordMatch(const Game *g);
#endif
