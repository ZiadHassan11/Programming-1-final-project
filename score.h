#ifndef SCORE_H
#define SCORE_H

#include "types.h"
int chainPoints(int length);
int scoreForPiece(char board[6][7], char piece);
void updateScores(Game *g);
int computerColumn(const Game *g);
#endif
