#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "save.h"
#include "board.h"

#define USED_IDS_FILE     "used_ids.txt"
#define FINISHED_IDS_FILE "finished_ids.txt"

static void makeFileName(int gameId, char fileName[])
{
    sprintf(fileName, "game_%d.txt", gameId);
}

/* Reads one line and removes the newline. Returns 0 at end of file */
static int readSaveLine(FILE *file, char line[])
{
    int i = 0;
    if (fgets(line, LINE_LEN, file) == NULL)
        return 0;
    while (line[i] != '\0' && line[i] != '\n' && line[i] != '\r')
        i++;
    line[i] = '\0';
    return 1;
}

/* Reads a line such as "TURN: 1" */
static int readNumber(FILE *file, const char label[], int *value)
{
    char line[LINE_LEN], word[20], extra;
    if (!readSaveLine(file, line))
        return 0;
    if (sscanf(line, "%19s %d %c", word, value, &extra) != 2)
        return 0;
    return strcmp(word, label) == 0;
}

/* Reads a name line: first word = first name, last word = last name */
static int readSavedName(FILE *file, const char label[], Player *player)
{
    char line[LINE_LEN];
    char *word, *next;

    if (!readSaveLine(file, line))
        return 0;
    word = strtok(line, " ");
    if (word == NULL || strcmp(word, label) != 0)
        return 0;

    word = strtok(NULL, " ");
    if (word == NULL || strlen(word) >= NAME_LEN)
        return 0;
    strcpy(player->first, word);
    player->middle[0] = '\0';
    player->last[0] = '\0';

    word = strtok(NULL, " ");
    while (word != NULL) {
        next = strtok(NULL, " ");
        if (strlen(word) >= NAME_LEN)
            return 0;
        if (next == NULL) {
            strcpy(player->last, word);
        } else {
            if (strlen(player->middle) + strlen(word) + 2 > NAME_LEN)
                return 0;
            if (player->middle[0] != '\0')
                strcat(player->middle, " ");
            strcat(player->middle, word);
        }
        word = next;
    }
    return 1;
}

static int readBoard(FILE *file, char board[ROWS][COLS])
{
    char line[LINE_LEN], cell[COLS], extra;
    int r, c;

    if (!readSaveLine(file, line) || strcmp(line, "BOARD:") != 0)
        return 0;
    for (r = 0; r < ROWS; r++) {
        if (!readSaveLine(file, line))
            return 0;
        if (sscanf(line, " %c %c %c %c %c %c %c %c", &cell[0], &cell[1],
                   &cell[2], &cell[3], &cell[4], &cell[5], &cell[6], &extra) != 7)
            return 0;
        for (c = 0; c < COLS; c++) {
            if (cell[c] == '.')
                board[r][c] = ' ';
            else if (cell[c] == 'X' || cell[c] == 'O')
                board[r][c] = cell[c];
            else
                return 0;
        }
    }
    return isBoardValid(board);
}

/* X moves first, so the piece counts must agree with whose turn it is */
static int turnMatchesBoard(const Game *game)
{
    int r, c, difference = 0;
    for (r = 0; r < ROWS; r++) {
        for (c = 0; c < COLS; c++) {
            if (game->board[r][c] == 'X') difference++;
            if (game->board[r][c] == 'O') difference--;
        }
    }
    return difference == game->turn - 1;
}

/* Fills game from the file. Returns 0 if anything is wrong */
static int readGame(FILE *file, int gameId, Game *game)
{
    char line[LINE_LEN], date[11], clock[9], mode[4], extra;
    int savedId, i;

    if (!readNumber(file, "GAME_ID:", &savedId) || savedId != gameId)
        return 0;
    game->id = savedId;

    if (!readSaveLine(file, line) ||
        sscanf(line, "TIMESTAMP: %10s %8s %c", date, clock, &extra) != 2)
        return 0;
    sprintf(game->startTime, "%s %s", date, clock);

    if (!readSaveLine(file, line) ||
        sscanf(line, "MODE: %3s %c", mode, &extra) != 1)
        return 0;
    if (strcmp(mode, "PvP") == 0)
        game->vsComputer = 0;
    else if (strcmp(mode, "PvC") == 0)
        game->vsComputer = 1;
    else
        return 0;

    if (!readNumber(file, "TURN:", &game->turn) ||
        (game->turn != 1 && game->turn != 2))
        return 0;

    for (i = 0; i < 2; i++) {
        if (!readSavedName(file, i == 0 ? "PLAYER1_NAME:" : "PLAYER2_NAME:", &game->players[i]))
            return 0;
        if (!readNumber(file, i == 0 ? "PLAYER1_AGE:" : "PLAYER2_AGE:", &game->players[i].age))
            return 0;
        if (!readNumber(file, i == 0 ? "PLAYER1_SCORE:" : "PLAYER2_SCORE:", &game->players[i].score))
            return 0;
        if (game->players[i].age < 0 || game->players[i].score < 0)
            return 0;
    }

    if (!readBoard(file, game->board) || isBoardFull(game->board) ||
        !turnMatchesBoard(game))
        return 0;
    return fgets(line, LINE_LEN, file) == NULL; /* nothing extra allowed */
}

SaveStatus saveGame(Game *game)
{
    char fileName[32], timestamp[20];
    time_t now;
    FILE *file;
    int i, r, c;

    if (!isBoardValid(game->board))
        return SAVE_CORRUPT;
    if (isBoardEmpty(game->board))
        return SAVE_EMPTY;

    now = time(NULL);
    strftime(timestamp, sizeof(timestamp), "%Y-%m-%d %H:%M:%S", localtime(&now));

    makeFileName(game->id, fileName);
    file = fopen(fileName, "w");
    if (file == NULL)
        return SAVE_IO_ERROR;

    fprintf(file, "GAME_ID: %d\n", game->id);
    fprintf(file, "TIMESTAMP: %s\n", timestamp);
    fprintf(file, "MODE: %s\n", game->vsComputer ? "PvC" : "PvP");
    fprintf(file, "TURN: %d\n", game->turn);
    for (i = 0; i < 2; i++) {
        fprintf(file, "PLAYER%d_NAME: %s %s %s\n", i + 1, game->players[i].first,
                game->players[i].middle, game->players[i].last);
        fprintf(file, "PLAYER%d_AGE: %d\n", i + 1, game->players[i].age);
        fprintf(file, "PLAYER%d_SCORE: %d\n", i + 1, game->players[i].score);
    }
    fprintf(file, "BOARD:\n");
    for (r = 0; r < ROWS; r++) {
        for (c = 0; c < COLS; c++)
            fprintf(file, "%c ", game->board[r][c] == ' ' ? '.' : game->board[r][c]);
        fprintf(file, "\n");
    }

    if (fclose(file) != 0)
        return SAVE_IO_ERROR;
    return SAVE_OK;
}

SaveStatus loadGame(int gameId, Game *game)
{
    char fileName[32];
    Game loaded = {0};
    FILE *file;
    int ok;

    makeFileName(gameId, fileName);
    file = fopen(fileName, "r");
    if (file == NULL)
        return SAVE_NOT_FOUND;

    ok = readGame(file, gameId, &loaded);
    fclose(file);
    if (!ok)
        return SAVE_CORRUPT;

    *game = loaded; /* undo/redo start empty; changed only if all was valid */
    return SAVE_OK;
}

int saveExists(int gameId)
{
    char fileName[32];
    FILE *file;

    makeFileName(gameId, fileName);
    file = fopen(fileName, "r");
    if (file == NULL)
        return 0;
    fclose(file);
    return 1;
}

int hasSavedGames(void)
{
    int id;
    for (id = 1000; id <= 9999; id++)
        if (saveExists(id))
            return 1;
    return 0;
}

SaveStatus deleteSave(int gameId)
{
    char fileName[32];
    makeFileName(gameId, fileName);
    if (!saveExists(gameId))
        return SAVE_NOT_FOUND;
    if (remove(fileName) != 0)
        return SAVE_IO_ERROR;
    return SAVE_OK;
}

static int isIdListed(const char *listName, int gameId)
{
    char line[LINE_LEN];
    int found = 0;
    FILE *file = fopen(listName, "r");

    if (file == NULL)
        return 0;
    while (!found && readSaveLine(file, line))
        found = atoi(line) == gameId;
    fclose(file);
    return found;
}

static void addId(const char *listName, int gameId)
{
    FILE *file = fopen(listName, "a");
    if (file == NULL) {
        printf("Warning: could not update %s.\n", listName);
        return;
    }
    fprintf(file, "%d\n", gameId);
    fclose(file);
}

/* Random start, then move forward until a free ID is found */
int generateGameId(void)
{
    int start = rand() % 9000, i;

    for (i = 0; i < 9000; i++) {
        int id = 1000 + (start + i) % 9000;
        if (!saveExists(id) && !isIdListed(USED_IDS_FILE, id)) {
            addId(USED_IDS_FILE, id);
            return id;
        }
    }
    return 0;
}

void markFinished(int gameId)
{
    addId(FINISHED_IDS_FILE, gameId);
}

int isFinished(int gameId)
{
    return isIdListed(FINISHED_IDS_FILE, gameId);
}
