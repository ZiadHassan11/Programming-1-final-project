#ifndef SCORE_H
#define SCORE_H

#include "types.h"


void updateScores(Game *g);
int computerColumn(const Game *g);
int chainPoints(int length);
int scoreForPiece(char board[6][7], char piece);
#endif
