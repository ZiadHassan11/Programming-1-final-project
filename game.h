#ifndef GAME_H
#define GAME_H

#define ROWS 6
#define COLS 7
#define NAME_LEN 30
#define LINE_LEN 128 /* must hold "PLAYER1_NAME: " plus three names */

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
    int oldScore; /* mover's score before this move, used by undo */
} Move;

typedef struct {
    int id;
    int vsComputer;
    int turn; /* 1 or 2 */
    char startTime[20];
    char board[ROWS][COLS];
    Player players[2];
    Move undo[ROWS * COLS];
    Move redo[ROWS * COLS];
    int undoCount;
    int redoCount;
} Game;

int newGame(Game *g, int vsComputer);
int loadSavedGame(Game *g);
int playGame(Game *g); /* 1 = match finished, 0 = player quit */

void restartGame(Game *g);
void makeMove(Game *g, int column);
int undoMove(Game *g);
int redoMove(Game *g);
int computerColumn(Game *g);

#endif
