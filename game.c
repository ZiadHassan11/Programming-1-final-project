#include <stdio.h>
#include <string.h>
#include "board.h"
#include "score.h"
#include "input.h"
#include "game.h"
#define GREEN "\033[32m"
#define RESET "\033[0m"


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
        readCommand(g);
    }
    printHUD(g);
    printBoard(g->board);
    int winner = 0;
    if(g->players[0].score > g->players[1].score) winner = 1;
    else if(g->players[1].score > g->players[0].score) winner = 2;
    AnnounceWinner(g, winner);
}