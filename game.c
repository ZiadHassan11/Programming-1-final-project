#include <stdio.h>
#include <string.h>
#include "board.h"
#include "score.h"
#include "input.h"
#include "game.h"
#define GREEN "\033[32m"
#define RESET "\033[0m"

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
void makeMove(Game *g, int column){
    char piece = (g->turn == 1) ? 'X' : 'O';
    int oldScore = g->players[g->turn - 1].score;

    dropPiece(g->board, column, piece);

    int row = 0;
    while(g->board[row][column - 1] == ' ') row++;

    Move m;
    m.row = row;
    m.col = column - 1;
    m.player = g->turn;
    m.oldScore = oldScore;
    g->undo[g->undoCount] = m;
    g->undoCount++;
    g->redoCount = 0;

    updateScores(g);
    if(g->turn == 1) g->turn = 2;
    else g->turn = 1;
}
void playGame(Game *g){
    restartGame(g);
    while(!isBoardFull(g->board)){
        printHUD(g);
        printBoard(g->board);
        int move = readMove(GREEN "\t\t\t[1-7] Drop | [U] Undo | [R] Redo | [N] Restart | [S] Save | [Q] Quit\n" RESET "\t\t\tYour choice: ");
        if(move == 'U'){ undoMove(g);    continue; }
        if(move == 'R'){ redoMove(g);    continue; }
        if(move == 'N'){ restartGame(g); continue; }
        if(move == 'Q'){ return; }
        if(move == 'S'){
            printf("Save is not available yet.\n");
            continue;
        }

        int column = move;
        if(isColumnFull(g->board, column)){
            printf("Column %d is full. Try another.\n", column);
            continue;
        }
        makeMove(g, column);
    }
    printHUD(g);
    printBoard(g->board);
    int winner = 0;
    if(g->players[0].score > g->players[1].score) winner = 1;
    else if(g->players[1].score > g->players[0].score) winner = 2;
    AnnounceWinner(g, winner);
}