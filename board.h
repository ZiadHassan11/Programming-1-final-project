#ifndef BOARD_H
#define BOARD_H

#include "game.h"

void enableColors(void);
void initializeBoard(char board[ROWS][COLS]);
void printBoard(char board[ROWS][COLS]);
int dropPiece(char board[ROWS][COLS], int column, char piece); /* column 1-7 */
int isColumnFull(char board[ROWS][COLS], int column);          /* column 1-7 */
int isBoardFull(char board[ROWS][COLS]);
int isBoardEmpty(char board[ROWS][COLS]);
int isBoardValid(char board[ROWS][COLS]);
void printHUD(const Game *g);
void AnnounceWinner(const Game *g, int winner);

#endif
