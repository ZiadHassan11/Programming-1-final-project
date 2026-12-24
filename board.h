#ifndef BOARD_H
#define BOARD_H

#include "types.h"
void initializeBoard(char board[6][7]);
void printBoard(char board[6][7]);
int dropPiece(char board[6][7], int column, char piece);
int readLine(char *buffer, int size);
void enableColors(void);
#endif
