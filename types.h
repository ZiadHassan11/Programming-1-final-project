#ifndef TYPES_H
#define TYPES_H

#define ROWS 6
#define COLS 7
#define NAME_LEN 30

typedef struct {
    char first[NAME_LEN], middle[NAME_LEN], last[NAME_LEN];
    int age;
    int score;
} Player;

typedef struct {
    int row, col, player;
    int oldScore;
} Move;

typedef struct {
    int id;
    int vsComputer;          /* 0 = PvP, 1 = PvC */
    int turn;                /* 1 or 2 */
    char board[ROWS][COLS];
    Player players[2];
    char startTime[20];
    Move undo[ROWS * COLS], redo[ROWS * COLS];
    int undoCount, redoCount;
} Game;

#endif