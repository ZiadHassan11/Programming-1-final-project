#include <stdio.h>
#include <string.h>
#include "board.h"
#include "score.h"
#include "input.h"
#include "game.h"
#define GREEN "\033[32m"
#define RESET "\033[0m"


/* Paste these into board.c (below scoreForPiece) and add the prototypes
   to board.h:
       void updateScores(Game *g);
       int undoMove(Game *g);
       int redoMove(Game *g);
       int restartGame(Game *g);
   Conventions used everywhere:
       turn / player are 1 or 2   (1 = X, 2 = O)
       a Move stores row, col (col is 0-6), player (1 or 2), oldScore */
#include <stdio.h>
#include "board.h"

void updateScores(Game *g){
    g->players[0].score = scoreForPiece(g->board, 'X');
    g->players[1].score = scoreForPiece(g->board, 'O');
}

int undoMove(Game *g){
    if(g->undoCount == 0){
        printf("Nothing to undo.\n");
        return 0;
    }
    g->undoCount--;
    Move m = g->undo[g->undoCount];
    g->board[m.row][m.col] = ' ';
    g->redo[g->redoCount] = m;
    g->redoCount++;
    g->turn = m.player;
    updateScores(g);
    return 1;
}

int redoMove(Game *g){
    if(g->redoCount == 0){
        printf("Nothing to redo.\n");
        return 0;
    }
    g->redoCount--;
    Move m = g->redo[g->redoCount];
    if(m.player == 1) g->board[m.row][m.col] = 'X';
    else g->board[m.row][m.col] = 'O';
    g->undo[g->undoCount] = m;
    g->undoCount++;
    if(m.player == 1) g->turn = 2;
    else g->turn = 1;
    updateScores(g);
    return 1;
}

int restartGame(Game *g){
    initializeBoard(g->board);
    g->turn = 1;
    g->undoCount = 0;
    g->redoCount = 0;
    g->players[0].score = 0;
    g->players[1].score = 0;
    return 1;
}
void playGame(Game *g){
    initializeBoard(g->board);
    g->undoCount = 0;
    g->redoCount = 0;
    int currentPlayer = 0;
    g->players[0].score = 0;
    g->players[1].score = 0;
    while(!isBoardFull(g->board)){
        g->turn = currentPlayer + 1;
        printHUD(g);
        printBoard(g->board);
        char piece = (currentPlayer == 0) ? 'X' : 'O';
        int move = readMove(GREEN "\t\t\t[1-7] Drop | [U] Undo | [R] Redo | [N] Restart | [S] Save | [Q] Quit\n" RESET);
        if(move == 'U'||move == 'u'){ undoMove(g);    continue; }
        if(move == 'R'||move == 'r'){ redoMove(g);    continue; }
        if(move == 'N'||move == 'n'){ restartGame(g); continue; }
        if(move == 'Q'||move == 'q'){ return; }       // leaves playGame, back to the menu
        // 'S' (save) goes here 

        int column = move;
        if(isColumnFull(g->board, column)){
            printf("Column %d is full. Try another.\n", column);
            continue;
        }
        dropPiece(g->board, column, piece);
        updateScores(g);
        currentPlayer = 1 - currentPlayer;
    }
    printHUD(g);
    printBoard(g->board);
    int winner = 0;
    if(g->players[0].score > g->players[1].score) winner = 1;
    else if(g->players[1].score > g->players[0].score) winner = 2;
    AnnounceWinner(g, winner);
}