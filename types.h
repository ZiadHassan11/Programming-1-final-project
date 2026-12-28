#ifndef TYPES_H
#define TYPES_H

#define ROWS 6
#define COLS 7
#define NAME_LEN 30
#define LINE_LEN 128
#define MAX_PLAYERS 200
#define MAX_MATCHES 500
#define FULL_LEN    90
#define REC_LINE    300

typedef struct {
    char first[NAME_LEN];
    char middle[NAME_LEN];
    char last[NAME_LEN];
    int age;
    int score;
} Player;

typedef struct {
    int row, col;
    int player;
    int oldScore;
} Move;

typedef struct {
    int id;
    int vsComputer;
    int turn;
    char startTime[20];
    char board[ROWS][COLS];
    Player players[2];
    Move undo[ROWS * COLS];
    Move redo[ROWS * COLS];
    int undoCount;
    int redoCount;
} Game;

typedef struct {
    char name[FULL_LEN];
    int age, matches, wins, losses, draws, highest;
} Profile;

typedef struct {
    int id, score1, score2;
    char when[20], mode[4], p1[FULL_LEN], p2[FULL_LEN];
} Result;


#endif