#include <stdio.h>
#include <math.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include "board.h"
#define RED    "\033[31m"
#define BLUE   "\033[34m"
#define RESET  "\033[0m"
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
    printf("\n\n\n\n");
    printf("\t\t\t  1   2   3   4   5   6   7\n");
    printf(RED "\t\t\t+---+---+---+---+---+---+---+\n");
    for(int i=0; i<6; i++){
        printf("\t\t\t");
        for(int j=0; j<7; j++){  
            printf(RED "|" RESET " %c ",board[i][j]);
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
int readLine(char *buffer, int size){
    if( fgets(buffer,size,stdin) == NULL ) return 0;
    if( strlen(buffer) > 0 && buffer[strlen(buffer)-1] == '\n' ){
        buffer[strlen(buffer)-1] = '\0';
    }else {
        int c;                          
        while ((c = getchar()) != '\n' && c != EOF);
    }
    return 1;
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
void printHUD(Game *game){
    printf("\n\n\n\n");
    printf("\t\t\tPlayer 1: %s %s %s | Age: %d | Score: %d\n", game->players[0].first, game->players[0].middle, game->players[0].last, game->players[0].age, game->players[0].score);
    printf("\t\t\tPlayer 2: %s %s %s | Age: %d | Score: %d\n", game->players[1].first, game->players[1].middle, game->players[1].last, game->players[1].age, game->players[1].score);
    printf("\t\t\tGame ID: %d | Vs Computer: %s | Turn: Player %d | Start Time: %s\n", game->id, game->vsComputer ? "Yes" : "No", game->turn, game->startTime);
}
