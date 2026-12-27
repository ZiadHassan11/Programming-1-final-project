#include <stdio.h>
#include <math.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include "board.h"
#define RED    "\033[31m"
#define BLUE   "\033[34m"
#define RESET  "\033[0m"
#define WHITE "\033[37m"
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
void printHUD(const Game *g){
    printf("\n\n\n\n");
    printf("\t\t\tPlayer 1: %s %s %s | Age: %d | Score: %d\n", g->players[0].first, g->players[0].middle, g->players[0].last, g->players[0].age, g->players[0].score);
    printf("\t\t\tPlayer 2: %s %s %s | Age: %d | Score: %d\n", g->players[1].first, g->players[1].middle, g->players[1].last, g->players[1].age, g->players[1].score);
    printf("\t\t\tGame ID: %d | Vs Computer: %s | Turn: Player %d | Start Time: %s\n", g->id, g->vsComputer ? "Yes" : "No", g->turn, g->startTime);
}
int checkWinner(char board[6][7], char piece){
    //  Horizontal
    for(int i=0; i<6; i++){
        for(int j=0; j<4; j++){
            if(board[i][j] == piece && board[i][j+1] == piece && board[i][j+2] == piece && board[i][j+3] == piece){
                return 1;
            }
        }
    }
    //  vertical
    for(int j=0; j<7; j++){
        for(int i=0; i<3; i++){
            if(board[i][j] == piece && board[i+1][j] == piece && board[i+2][j] == piece && board[i+3][j] == piece){
                return 1;
            }
        }
    }
    // bottom left l7ad top right diagonally
    for(int i=3; i<6; i++){
        for(int j=0; j<4; j++){
            if(board[i][j] == piece && board[i-1][j+1] == piece && board[i-2][j+2] == piece && board[i-3][j+3] == piece){
                return 1;
            }
        }
    }
    // top left l7ad bottom right diagonally
    for(int i=0; i<3; i++){
        for(int j=0; j<4; j++){
            if(board[i][j] == piece && board[i+1][j+1] == piece && board[i+2][j+2] == piece && board[i+3][j+3] == piece){
                return 1;
            }
        }
    }
    return 0;
}
void AnnounceWinner(const Game *g, int winner){
    if(winner == 0){
        printf("\n\n\t\t\tGAME OVER! It's a Draw!\n");
    }else{
        printf("\n\n\t\t\tGAME OVER! Player %d (%s %s %s) Wins!\n", winner, g->players[winner-1].first, g->players[winner-1].middle, g->players[winner-1].last);
    }
}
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
int readIntInRange(const char *prompt, int min, int max){
    char buf[100];
    while(1){
        printf("%s", prompt);
        if(!readLine(buf, sizeof buf)){
            printf("\nInput closed. Exiting program.\n");
            exit(0);
        }

        int len = strlen(buf);
        if(len == 0 || len > 9){
            printf("Invalid input. Enter a number from %d to %d.\n", min, max);
            continue;
        }

        int allDigits = 1;
        for(int i = 0; i < len; i++){
            if(!isdigit(buf[i])) allDigits = 0;
        }
        if(!allDigits){
            printf("Invalid input. Enter a number from %d to %d.\n", min, max);
            continue;
        }

        int value = atoi(buf);
        if(value < min || value > max){
            printf("Out of range. Enter a number from %d to %d.\n", min, max);
            continue;
        }
        return value;
    }
}
void playGame(Game *g){
    initializeBoard(g->board);
    g->turn = 1;
    g->undoCount = 0;
    g->redoCount = 0;
    g->players[0].score = 0;
    g->players[1].score = 0;
    while(!isBoardFull(g->board)){
        printHUD(g);
        printBoard(g->board);
        char piece = (g->turn == 1) ? 'X' : 'O';
        int column = readIntInRange("Enter column (1-7): ", 1, 7);
        if(isColumnFull(g->board, column)){
            printf("Column %d is full. Try another.\n", column);
            continue;
        }
        dropPiece(g->board, column, piece);
        g->players[0].score = scoreForPiece(g->board, 'X');
        g->players[1].score = scoreForPiece(g->board, 'O');
        if(g->turn == 1) g->turn++;
        else g->turn--;
    }
    printBoard(g->  board);
    int winner = 0;
    if(g->players[0].score > g->players[1].score) winner = 1;
    else if(g->players[1].score > g->players[0].score) winner = 2;
    AnnounceWinner(g, winner);
}