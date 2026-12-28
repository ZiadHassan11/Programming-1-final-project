#ifndef TYPES_H
#define TYPES_H

#define ROWS 6
#define COLS 7
#define NAME_LEN 160
#define LINE_LEN 512

typedef struct {
    char first[NAME_LEN], middle[NAME_LEN], last[NAME_LEN];
    int age;
    int score;
    int matches;
    int wins;
    int losses;
    int draws;
    int highest;
} Player;

typedef struct {
    int row, col, player;
    int oldScore;
} Move;

typedef struct {
    int id;
    int vsComputer;         
    int turn;  
    char board[ROWS][COLS];
    Player players[2];
    char startTime[20];
    Move undo[ROWS * COLS], redo[ROWS * COLS];
    int undoCount, redoCount;
} Game;
typedef struct {
    int id, score1, score2, outcome;
    char when[20], mode[4], p1[NAME_LEN], p2[NAME_LEN];
} Match;


#endif