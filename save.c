#include <stdio.h>
#include <string.h>
#include <time.h>
#include "save.h"

void makeFileName(int gameId, char fileName[])
{
    sprintf(fileName, "game_%d.txt", gameId);
}

/* Every piece must be valid and have no empty cell under it */
int isBoardValid(const char board[ROWS][COLS])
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

/* Pieces fall to the bottom, so checking the bottom row is enough */
int isBoardEmpty(const char board[ROWS][COLS])
{
    int c;
    for (c = 0; c < COLS; c++) {
        if (board[ROWS - 1][c] != ' ')
            return 0;
    }
    return 1;
}

/* Reads one line and removes the newline. Returns 0 at end of file */
int readSaveLine(FILE *file, char line[])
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
int readNumber(FILE *file, const char label[], int *value)
{
    char line[LINE_LEN], word[20], extra;
    if (!readSaveLine(file, line))
        return 0;
    if (sscanf(line, "%19s %d %c", word, value, &extra) != 2)
        return 0;
    return strcmp(word, label) == 0;
}

/* Reads a name line: first word = first name, last word = last name */
int readName(FILE *file, const char label[], Player *player)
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

int readBoard(FILE *file, char board[ROWS][COLS])
{
    char line[LINE_LEN], cell[7], extra;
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

/* Fills game from the file. Returns 0 if anything is wrong */
int readGame(FILE *file, int gameId, Game *game)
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
        if (!readName(file, i == 0 ? "PLAYER1_NAME:" : "PLAYER2_NAME:", &game->players[i]))
            return 0;
        if (!readNumber(file, i == 0 ? "PLAYER1_AGE:" : "PLAYER2_AGE:", &game->players[i].age))
            return 0;
        if (!readNumber(file, i == 0 ? "PLAYER1_SCORE:" : "PLAYER2_SCORE:", &game->players[i].score))
            return 0;
        if (game->players[i].age < 0 || game->players[i].score < 0)
            return 0;
    }

    if (!readBoard(file, game->board))
        return 0;
    return fgets(line, LINE_LEN, file) == NULL; /* nothing extra allowed */
}

SaveStatus saveGame(const Game *game)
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

    loaded.undoCount = 0;
    loaded.redoCount = 0;
    *game = loaded; /* change the real game only if everything was valid */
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
    for (id = 1000; id <= 9999; id++) {
        if (saveExists(id))
            return 1;
    }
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