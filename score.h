#ifndef SCORE_H
#define SCORE_H

#include "types.h"


int linevalue(int length);
int countline(const Game *g, int row, int col, int dRow, int dCol, char piece);
int playerScore(const Game *g, char piece);
void updateScores(Game *g);
int isValidColumn(const Game *g, int column);
int computerColumn(const Game *g);
int chainPoints(int length);
int scoreForPiece(char board[6][7], char piece);
#endif
