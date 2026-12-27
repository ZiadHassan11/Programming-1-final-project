#include <stdio.h>
#include <math.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include "board.h"
#include "score.h"
#include "input.h"
#include "game.h"

#define RED    "\033[31m"
#define BLUE   "\033[34m"
#define RESET  "\033[0m"
#define WHITE "\033[37m"
#define YELLOW "\033[33m"
#ifdef _WIN32
#include <windows.h>

#endif
int undoMove(Game *g){
    if(g->undoCount > 0){
        Move lastMove = g->undo[g->undoCount - 1];
        g->board[lastMove.row][lastMove.col] = ' ';
        g->redo[g->redoCount++] = lastMove;
        g->undoCount--;
        g->turn = lastMove.player;
        updateScores(g);
        return 1;
    }
    return 0;
}
int redoMove(Game *g){
    if(g->redoCount > 0){
        Move lastRedo = g->redo[g->redoCount - 1];
        g->board[lastRedo.row][lastRedo.col] = (lastRedo.player == 0) ? 'X' : 'O';
        g->undo[g->undoCount++] = lastRedo;
        g->redoCount--;
        g->turn = (lastRedo.player + 1) % 2;
        updateScores(g);
        return 1;
    }
    return 0;
}
int restartGame(Game *g){
    memset(g->board, ' ', sizeof(g->board));
    g->turn = 0;
    g->undoCount = 0;
    g->redoCount = 0;
    updateScores(g);
    return 1;
    
}
void playGame(Game *g){
    char board[6][7];
    initializeBoard(board);
    int currentPlayer = 0;
    g->players[0].score = 0;
    g->players[1].score = 0;
    while(!isBoardFull(board)){
        g->turn = currentPlayer + 1;
        printHUD(g);
        printBoard(board);
        char piece = (currentPlayer == 0) ? 'X' : 'O';
        int column = readIntInRange("Enter column (1-7): ", 1, 7);
        if(isColumnFull(board, column)){
            printf("Column %d is full. Try another.\n", column);
            continue;
        }
        dropPiece(board, column, piece);
        g->players[0].score = scoreForPiece(board, 'X');
        g->players[1].score = scoreForPiece(board, 'O');
        currentPlayer = 1 - currentPlayer;
    }
    printBoard(board);
    int winner = 0;
    if(g->players[0].score > g->players[1].score) winner = 1;
    else if(g->players[1].score > g->players[0].score) winner = 2;
    AnnounceWinner(g, winner);
}