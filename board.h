#ifndef BOARD_H
#define BOARD_H

#include "types.h"
void enableColors(void);
void initializeBoard(char board[6][7]);
void printBoard(char board[6][7]);
int dropPiece(char board[6][7], int column, char piece);
int isValidColumn(const Game *g, int column);
int isColumnFull(char board[6][7], int column);
int isBoardFull(char board[6][7]);
void printHUD(const Game *g);
void AnnounceWinner(const Game *g, int winner);
#endif
