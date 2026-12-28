#include "score.h"

int chainPoints(int length)
{
    if (length == 4) return 100;
    if (length == 5) return 150;
    if (length >= 6) return 200;
    return 0;
}
static int countDirection(char board[ROWS][COLS], int r, int c, int dr, int dc)
{
    char piece = board[r][c];
    int count = 0;

    r += dr;
    c += dc;
    while (r >= 0 && r < ROWS && c >= 0 && c < COLS && board[r][c] == piece) {
        count++;
        r += dr;
        c += dc;
    }
    return count;
}

int scoreForMove(char board[ROWS][COLS], int row, int col)
{
    int dr[4] = {0, 1, 1, -1};
    int dc[4] = {1, 0, 1,  1};
    int d, total = 0;

    for (d = 0; d < 4; d++) {
        int length = 1 + countDirection(board, row, col, dr[d], dc[d])
                       + countDirection(board, row, col, -dr[d], -dc[d]);
        total += chainPoints(length);
    }
    return total;
}
