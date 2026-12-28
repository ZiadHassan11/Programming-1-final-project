#include <stdio.h>
#include "board.h"
#include "score.h"
#include "input.h"

#define RED    "\033[31m"
#define BLUE   "\033[34m"
#define RESET  "\033[0m"
#define WHITE "\033[37m"
#define YELLOW "\033[33m"
#define GREEN "\033[32m"
#ifdef _WIN32
#include <windows.h>

#endif
void enableColors(void)
{
#ifdef _WIN32
    HANDLE out = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode = 0;

    if (GetConsoleMode(out, &mode))
        SetConsoleMode(out, mode | 0x0004);
#endif
}

void initializeBoard(char board[6][7]){
    for(int i=0; i<6; i++){
        for(int j=0; j<7; j++){
            board[i][j]=' ';
        }
    }
}
void printBoard(char board[6][7]){
    printf("\n\n");
    printf("\t\t\t  1   2   3   4   5   6   7\n");
    printf(RED "\t\t\t+---+---+---+---+---+---+---+\n");
    for(int i=0; i<6; i++){
        printf("\t\t\t");
        for(int j=0; j<7; j++){  
            printf(RED "|" WHITE " %c " RESET, board[i][j]);
        }
        printf(RED "|\n");
        printf("\t\t\t+---+---+---+---+---+---+---+\n" RESET);
    }
}
int dropPiece(char board[6][7], int column, char piece){
    if(column<1 || column>7) return 0;
    int col = column-1;
    for(int i=5; i>=0; i--){
        if( board[i][col] == ' '){
        board[i][col] = piece;
        return 1;
        }
    }
    return 0;
}
int isColumnFull(char board[6][7], int column){
    if(column<1 || column>7) return 1;
    int col = column-1;
    return board[0][col] != ' ';
}
int isBoardFull(char board[6][7]){
    for(int j=0; j<7; j++){
        if(board[0][j] == ' ') return 0;
    }
    return 1;
}
int isValidColumn(const Game *g, int column){
    return column >= 0 && column < COLS && g->board[0][column] == ' ';
}
void printHUD(const Game *g){
    printf("\n\n");
    printf(BLUE "\t\t\tPlayer 1 (X): %s %s %s | (Age: %d) | Score: %d\n", g->players[0].first, g->players[0].middle, g->players[0].last, g->players[0].age, g->players[0].score);
    printf("\t\t\tPlayer 2 (O): %s %s %s | (Age: %d) | Score: %d\n" RESET, g->players[1].first, g->players[1].middle, g->players[1].last, g->players[1].age, g->players[1].score);
    printf("\t\t\tGame ID: %d | Vs Computer: %s | Turn: Player %d | Start Time: %s\n", g->id, g->vsComputer ? "Yes" : "No", g->turn, g->startTime);
    printf(YELLOW "\t\t\tCurrent Turn: %s %s %s [%c]" RESET, g->players[g->turn - 1].first, g->players[g->turn - 1].middle, g->players[g->turn - 1].last, (g->turn == 1) ? 'X' : 'O');
}
void AnnounceWinner(const Game *g, int winner){
    if(winner == 0){
        printf("\n\n\t\t\tGAME OVER! It's a Draw!\n");
    }else{
        printf("\n\n\t\t\tGAME OVER! Player %d (%s %s %s) Wins!\n", winner, g->players[winner-1].first, g->players[winner-1].middle, g->players[winner-1].last);
    }
printf("\t\t\tFinal score: %d - %d\n", g->players[0].score, g->players[1].score);
}
