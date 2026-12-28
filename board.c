#include <stdio.h>
#include "board.h"

#define RED    "\033[31m"
#define BLUE   "\033[34m"
#define RESET  "\033[0m"
#define WHITE  "\033[37m"
#define YELLOW "\033[33m"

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

void initializeBoard(char board[ROWS][COLS])
{
    int r, c;
    for (r = 0; r < ROWS; r++)
        for (c = 0; c < COLS; c++)
            board[r][c] = ' ';
}

void printBoard(char board[ROWS][COLS])
{
    int r, c;
    printf("\n\n");
    printf("\t\t\t  1   2   3   4   5   6   7\n");
    printf(RED "\t\t\t+---+---+---+---+---+---+---+\n");
    for (r = 0; r < ROWS; r++) {
        printf("\t\t\t");
        for (c = 0; c < COLS; c++)
            printf(RED "|" WHITE " %c " RESET, board[r][c]);
        printf(RED "|\n");
        printf("\t\t\t+---+---+---+---+---+---+---+\n" RESET);
    }
}

int dropPiece(char board[ROWS][COLS], int column, char piece)
{
    int r;
    if (column < 1 || column > COLS)
        return 0;
    for (r = ROWS - 1; r >= 0; r--) {
        if (board[r][column - 1] == ' ') {
            board[r][column - 1] = piece;
            return 1;
        }
    }
    return 0;
}

int isColumnFull(char board[ROWS][COLS], int column) /*checks only highest cell in column*/
{
    if (column < 1 || column > COLS)
        return 1;
    return board[0][column - 1] != ' ';
}

int isBoardFull(char board[ROWS][COLS])  /*checks only highest row*/
{
    int c;
    for (c = 0; c < COLS; c++)
        if (board[0][c] == ' ')
            return 0;
    return 1;
}

int isBoardEmpty(char board[ROWS][COLS]) /*checks only lowest row*/
{
    int c;
    for (c = 0; c < COLS; c++)
        if (board[ROWS - 1][c] != ' ')
            return 0;
    return 1;
}

int isBoardValid(char board[ROWS][COLS])
{
    int r, c;
    for (r = 0; r < ROWS; r++) {
        for (c = 0; c < COLS; c++) {
            if (board[r][c] != ' ' && board[r][c] != 'X' && board[r][c] != 'O')
                return 0;
            if (board[r][c] != ' ' && r < ROWS - 1 && board[r + 1][c] == ' ')
                return 0;
        }
    }
    return 1;
}

static void printPlayer(const Player *p, int number, char piece, int isComputer)
{
    if (isComputer) {
        printf(BLUE "\t\t\tPlayer %d (%c): Computer | Score: %d\n" RESET,
               number, piece, p->score);
        return;
    }
    printf(BLUE "\t\t\tPlayer %d (%c): %s %s %s (Age: %d) | Score: %d\n" RESET,
           number, piece, p->first, p->middle, p->last, p->age, p->score);
}

void printHUD(const Game *g)
{
    const Player *current = &g->players[g->turn - 1];

    printf("\n\n\t\t\tCONNECT 4 | Game ID: #%d | Mode: %s\n",
           g->id, g->vsComputer ? "PvC" : "PvP");
    printPlayer(&g->players[0], 1, 'X', 0);
    printPlayer(&g->players[1], 2, 'O', g->vsComputer);
    if (g->vsComputer && g->turn == 2)
        printf(YELLOW "\t\t\tCurrent Turn: Computer [O]" RESET);
    else
        printf(YELLOW "\t\t\tCurrent Turn: %s %s %s [%c]" RESET,
               current->first, current->middle, current->last,
               g->turn == 1 ? 'X' : 'O');
}

void AnnounceWinner(const Game *g, int winner)
{
    if (winner == 0) {
        printf("\n\n\t\t\tGAME OVER! It's a Draw!\n");
    } else if (g->vsComputer && winner == 2) {
        printf("\n\n\t\t\tGAME OVER! Player 2 (Computer) Wins!\n");
    } else {
        const Player *p = &g->players[winner - 1];
        printf("\n\n\t\t\tGAME OVER! Player %d (%s %s %s) Wins!\n",
               winner, p->first, p->middle, p->last);
    }
    printf("\t\t\tFinal score: %d - %d\n", g->players[0].score, g->players[1].score);
}
