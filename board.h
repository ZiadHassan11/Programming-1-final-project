#ifndef BOARD_H
#define BOARD_H

#include "types.h"
void initializeBoard(char board[6][7]);
void printBoard(char board[6][7]);
int dropPiece(char board[6][7], int column, char piece);
int readLine(char *buffer, int size);
void enableColors(void);
int isColumnFull(char board[6][7], int column);
int isBoardFull(char board[6][7]);
void printHUD(const Game *g);
int checkWinner(char board[6][7], char piece);
void AnnounceWinner(const Game *g, int winner); 
void playGame(Game *g); 
  
#endif
