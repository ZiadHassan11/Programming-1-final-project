
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "game.h"
#include "board.h"
#include "score.h"
#include "input.h"
#include "save.h"
#include "records.h"

#define GREEN "\033[32m"
#define RESET "\033[0m"

/* Start a new game */
int newGame(Game *g, int vsComputer)
{
    time_t now;

    now = time(NULL);

    memset(g, 0, sizeof(*g));

    g->vsComputer = vsComputer;

    ReadPlayer(&g->players[0], 1);

    if (vsComputer == 1) {
        strcpy(g->players[1].first, "Computer");
    }
    else {
        ReadPlayer(&g->players[1], 2);
    }

    g->id = generateGameId();

    if (g->id == 0) {
        printf("No free Game IDs left.\n");
        return 0;
    }

    strftime(g->startTime, sizeof(g->startTime),
             "%Y-%m-%d %H:%M:%S", localtime(&now));

    restartGame(g);

    return 1;
}

/* Load a saved game */
int loadSavedGame(Game *g)
{
    int id;
    SaveStatus status;

    if (!hasSavedGames()) {
        printf("No saved games found!\n");
        return 0;
    }

    id = readIntInRange("Enter Game ID to load: ", 1000, 9999);

    if (isFinished(id)) {
        printf("Error: Game ID #%d has already finished and cannot be loaded.\n", id);
        return 0;
    }

    status = loadGame(id, g);

    if (status == SAVE_NOT_FOUND) {
        printf("Error: no saved game with ID #%d.\n", id);
    }
    else if (status != SAVE_OK) {
        printf("Error: the save file for #%d is damaged.\n", id);
    }

    if (status == SAVE_OK)
        return 1;

    return 0;
}

/* Restart the game */
void restartGame(Game *g)
{
    initializeBoard(g->board);

    g->turn = 1;
    g->undoCount = 0;
    g->redoCount = 0;

    g->players[0].score = 0;
    g->players[1].score = 0;
}

/* Apply a move to the board */
static void applyMove(Game *g, Move m)
{
    if (m.player == 1)
        g->board[m.row][m.col] = 'X';
    else
        g->board[m.row][m.col] = 'O';

    g->players[m.player - 1].score +=
        scoreForMove(g->board, m.row, m.col);

    g->undo[g->undoCount] = m;
    g->undoCount++;

    if (m.player == 1)
        g->turn = 2;
    else
        g->turn = 1;
}

/* Make a move in a selected column */
void makeMove(Game *g, int column)
{
    Move m;

    if (isColumnFull(g->board, column))
        return;

    m.col = column - 1;
    m.row = ROWS - 1;

    while (g->board[m.row][m.col] != ' ') {
        m.row--;
    }

    m.player = g->turn;
    m.oldScore = g->players[g->turn - 1].score;

    applyMove(g, m);

    g->redoCount = 0;
}

/* Undo one move */
static void undoOne(Game *g)
{
    Move m;

    g->undoCount--;
    m = g->undo[g->undoCount];

    g->board[m.row][m.col] = ' ';

    g->players[m.player - 1].score = m.oldScore;

    g->redo[g->redoCount] = m;
    g->redoCount++;

    g->turn = m.player;
}

/* Undo the last move */
int undoMove(Game *g)
{
    if (g->undoCount == 0) {
        printf("Nothing to undo.\n");
        return 0;
    }

    undoOne(g);

    while (g->vsComputer && g->turn != 1) {
        undoOne(g);
    }

    return 1;
}

/* Redo a previous move */
int redoMove(Game *g)
{
    if (g->redoCount == 0) {
        printf("Nothing to redo.\n");
        return 0;
    }

    g->redoCount--;
    applyMove(g, g->redo[g->redoCount]);

    if (g->vsComputer && g->turn == 2 && g->redoCount > 0) {
        g->redoCount--;
        applyMove(g, g->redo[g->redoCount]);
    }

    return 1;
}

/* Choose a random column for the computer */
int computerColumn(Game *g)
{
    int column;

    do {
        column = rand() % COLS + 1;
    } while (isColumnFull(g->board, column));

    return column;
}

/* Save the current game */
static void saveCurrentGame(Game *g)
{
    SaveStatus status;

    status = saveGame(g);

    if (status == SAVE_OK) {
        printf("Game saved to game_%d.txt\n", g->id);
    }
    else if (status == SAVE_EMPTY) {
        printf("Cannot save an empty game. Make at least one move first.\n");
    }
    else {
        printf("Error: could not save the game.\n");
    }
}

/* Main game loop */
int playGame(Game *g)
{
    int winner = 0;

    while (!isBoardFull(g->board)) {
        int move;

        if (g->vsComputer && g->turn == 2) {
            int column;

            column = computerColumn(g);

            printf("\n\t\t\tComputer plays column %d\n", column);

            makeMove(g, column);

            continue;
        }

        printHUD(g);
        printBoard(g->board);

        move = readMove(GREEN
                        "\t\t\t[1-7] Drop | [U] Undo | [R] Redo | [N] Restart | [S] Save | [Q] Quit\n"
                        RESET "\t\t\tYour choice: ");

        if (move == 'U') {
            undoMove(g);
        }
        else if (move == 'R') {
            redoMove(g);
        }
        else if (move == 'N') {
            restartGame(g);
        }
        else if (move == 'S') {
            saveCurrentGame(g);
        }
        else if (move == 'Q') {
            return 0;
        }
        else if (isColumnFull(g->board, move)) {
            printf("Column %d is full. Try another.\n", move);
        }
        else {
            makeMove(g, move);
        }
    }

    printHUD(g);
    printBoard(g->board);

    if (g->players[0].score > g->players[1].score) {
        winner = 1;
    }
    else if (g->players[1].score > g->players[0].score) {
        winner = 2;
    }

    AnnounceWinner(g, winner);

    recordMatch(g);
    markFinished(g->id);
    deleteSave(g->id);

    return 1;
}
