#include <stdio.h>
#include <math.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include "score.h"
#include "board.h"

int chainPoints(int length){
    if(length == 4) return 100;
    if(length == 5) return 150;
    if(length >= 6) return 200;
    return 0;
}
int scoreForPiece(char board[6][7], char piece){
    int dr[4] = {0, 1, 1, -1};
    int dc[4] = {1, 0, 1,  1};
    int total = 0;
    for(int r = 0; r < 6; r++){
        for(int c = 0; c < 7; c++){
            if(board[r][c] != piece) continue;
            for(int d = 0; d < 4; d++){
                int pr = r - dr[d];
                int pc = c - dc[d];
                if(pr >= 0 && pr < 6 && pc >= 0 && pc < 7 && board[pr][pc] == piece){
                    continue;   /*so we count every chain once*/
                }
                int length = 0;
                int rr = r, rc = c;
                while(rr >= 0 && rr < 6 && rc >= 0 && rc < 7 && board[rr][rc] == piece){
                    length++;
                    rr += dr[d];
                    rc += dc[d];
                    /*increase chain length in current direction*/
                }
                total += chainPoints(length);
            }
        }
    }
    return total;
}
void updateScores(Game *g){
    g->players[0].score = scoreForPiece(g->board, 'X');
    g->players[1].score = scoreForPiece(g->board, 'O');
}
int computerColumn(const Game *g){
    int bestScore = -1;
    int bestColumn = -1;
    for(int col=0; col<COLS; col++){
        if(isValidColumn(g, col)){
            Game tempGame = *g;
            dropPiece(tempGame.board, col+1, 'O');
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