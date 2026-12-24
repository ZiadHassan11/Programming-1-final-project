#include <stdio.h>
#include <math.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include "score.h"
#include "board.h"

int linevalue(int length){
    if(length==4) return 100;
    else if(length==5) return 150;
    else if(length==6) return 200;
    else return 0;
}
int countline(const Game *g, int row, int col, int dRow, int dCol, char piece){
    int count = 0;
    for(int i=0; i<4; i++){
        int r = row + i*dRow;
        int c = col + i*dCol;
        if(r>=0 && r<6 && c>=0 && c<7 && g->board[r][c] == piece){
            count++;
        }else{
            break;
        }
    }
    return count;
}
int playerScore(const Game *g, char piece){
    int score = 0;
    for(int i=0; i<6; i++){
        for(int j=0; j<7; j++){
            if(g->board[i][j] == piece){
                score += linevalue(countline(g, i, j, 0, 1, piece)); // horizontal
                score += linevalue(countline(g, i, j, 1, 0, piece)); // vertical
                score += linevalue(countline(g, i, j, 1, 1, piece)); // diagonal down-right
                score += linevalue(countline(g, i, j, -1, 1, piece)); // diagonal up-right
            }
        }
    }
    return score;
}
void updateScores(Game *g){
    g->players[0].score = playerScore(g, 'X');
    g->players[1].score = playerScore(g, 'O');
}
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
int isValidColumn(const Game *g, int column){
    return column >= 0 && column < COLS && g->board[0][column] == ' ';
}
int computerColumn(const Game *g){
    int bestScore = -1;
    int bestColumn = -1;
    for(int col=0; col<COLS; col++){
        if(isValidColumn(g, col)){
            Game tempGame = *g;
            dropPiece(tempGame.board, col, 'O');
            updateScores(&tempGame);
            int score = tempGame.players[1].score;
            if(score > bestScore){
                bestScore = score;
                bestColumn = col;
            }
        }
    }
    return bestColumn;
}