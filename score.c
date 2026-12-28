
#include "score.h"

int chainPoints(int length)
{
    if (length == 4)
    {
        return 100;
    }
    else if (length == 5)
    {
        return 150;
    }
    else if (length >= 6)
    {
        return 200;
    }
    else
    {
        return 0;
    }
}

static int countDirection(char board[ROWS][COLS], int r, int c, int dr, int dc)
{
    char piece = board[r][c];
    int count = 0;

    r = r + dr;
    c = c + dc;

    while (r >= 0 && r < ROWS && c >= 0 && c < COLS)
    {
        if (board[r][c] != piece)
        {
            break;
        }

        count++;
        r = r + dr;
        c = c + dc;
    }

    return count;
}

int scoreForMove(char board[ROWS][COLS], int row, int col)
{
    int dr[4] = {0, 1, 1, -1};
    int dc[4] = {1, 0, 1, 1};
    int d;
    int total = 0;

    for (d = 0; d < 4; d++)
    {
        int length;

        length = 1 + countDirection(board, row, col, dr[d], dc[d])
                   + countDirection(board, row, col, -dr[d], -dc[d]);

        total = total + chainPoints(length);
    }

    return total;
}
