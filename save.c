
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "save.h"
#include "board.h"

#define USED_IDS_FILE "used_ids.txt"
#define FINISHED_IDS_FILE "finished_ids.txt"

/* Create the save file name */
static void makeFileName(int gameId, char fileName[])
{
    sprintf(fileName, "game_%d.txt", gameId);
}

/* Read a line from the file */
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

/* Read a number from a line */
static int readNumber(FILE *file, const char label[], int *value)
{
    char line[LINE_LEN];
    char word[20];
    char extra;

    if (!readSaveLine(file, line))
        return 0;

    if (sscanf(line, "%19s %d %c", word, value, &extra) != 2)
        return 0;

    if (strcmp(word, label) != 0)
        return 0;

    return 1;
}

/* Read the player's name */
static int readSavedName(FILE *file, const char label[], Player *player)
{
    char line[LINE_LEN];
    char *word;
    char *next;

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
        }
        else {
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

/* Read the board from the save file */
static int readBoard(FILE *file, char board[ROWS][COLS])
{
    char line[LINE_LEN];
    char cell[COLS];
    char extra;
    int r, c;

    if (!readSaveLine(file, line))
        return 0;

    if (strcmp(line, "BOARD:") != 0)
        return 0;

    for (r = 0; r < ROWS; r++) {
        if (!readSaveLine(file, line))
            return 0;

        if (sscanf(line, " %c %c %c %c %c %c %c %c",
                   &cell[0], &cell[1], &cell[2], &cell[3],
                   &cell[4], &cell[5], &cell[6], &extra) != 7)
            return 0;

        for (c = 0; c < COLS; c++) {
            if (cell[c] == '.') {
                board[r][c] = ' ';
            }
            else if (cell[c] == 'X' || cell[c] == 'O') {
                board[r][c] = cell[c];
            }
            else {
                return 0;
            }
        }
    }

    if (!isBoardValid(board))
        return 0;

    return 1;
}

/* Check if the board matches the current turn */
static int turnMatchesBoard(const Game *game)
{
    int r, c;
    int difference = 0;

    for (r = 0; r < ROWS; r++) {
        for (c = 0; c < COLS; c++) {

            if (game->board[r][c] == 'X')
                difference++;

            if (game->board[r][c] == 'O')
                difference--;
        }
    }

    if (difference == game->turn - 1)
        return 1;

    return 0;
}

/* Read all game information */
static int readGame(FILE *file, int gameId, Game *game)
{
    char line[LINE_LEN];
    char date[11], clock[9], mode[4];
    char extra;
    int savedId;
    int i;

    if (!readNumber(file, "GAME_ID:", &savedId))
        return 0;

    if (savedId != gameId)
        return 0;

    game->id = savedId;

    if (!readSaveLine(file, line))
        return 0;

    if (sscanf(line, "TIMESTAMP: %10s %8s %c",
               date, clock, &extra) != 2)
        return 0;

    sprintf(game->startTime, "%s %s", date, clock);

    if (!readSaveLine(file, line))
        return 0;

    if (sscanf(line, "MODE: %3s %c", mode, &extra) != 1)
        return 0;

    if (strcmp(mode, "PvP") == 0)
        game->vsComputer = 0;
    else if (strcmp(mode, "PvC") == 0)
        game->vsComputer = 1;
    else
        return 0;

    if (!readNumber(file, "TURN:", &game->turn))
        return 0;

    if (game->turn != 1 && game->turn != 2)
        return 0;

    for (i = 0; i < 2; i++) {

        if (i == 0) {
            if (!readSavedName(file, "PLAYER1_NAME:", &game->players[i]))
                return 0;

            if (!readNumber(file, "PLAYER1_AGE:", &game->players[i].age))
                return 0;

            if (!readNumber(file, "PLAYER1_SCORE:", &game->players[i].score))
                return 0;
        }
        else {
            if (!readSavedName(file, "PLAYER2_NAME:", &game->players[i]))
                return 0;

            if (!readNumber(file, "PLAYER2_AGE:", &game->players[i].age))
                return 0;

            if (!readNumber(file, "PLAYER2_SCORE:", &game->players[i].score))
                return 0;
        }

        if (game->players[i].age < 0 || game->players[i].score < 0)
            return 0;
    }

    if (!readBoard(file, game->board))
        return 0;

    if (isBoardFull(game->board))
        return 0;

    if (!turnMatchesBoard(game))
        return 0;

    if (fgets(line, LINE_LEN, file) != NULL)
        return 0;

    return 1;
}

/* Save the current game */
SaveStatus saveGame(Game *game)
{
    char fileName[32];
    char timestamp[20];
    time_t now;
    FILE *file;
    int i, r, c;

    if (!isBoardValid(game->board))
        return SAVE_CORRUPT;

    if (isBoardEmpty(game->board))
        return SAVE_EMPTY;

    now = time(NULL);

    strftime(timestamp, sizeof(timestamp), "%Y-%m-%d %H:%M:%S",
             localtime(&now));

    makeFileName(game->id, fileName);

    file = fopen(fileName, "w");

    if (file == NULL)
        return SAVE_IO_ERROR;

    fprintf(file, "GAME_ID: %d\n", game->id);
    fprintf(file, "TIMESTAMP: %s\n", timestamp);

    if (game->vsComputer)
        fprintf(file, "MODE: PvC\n");
    else
        fprintf(file, "MODE: PvP\n");

    fprintf(file, "TURN: %d\n", game->turn);

    for (i = 0; i < 2; i++) {

        fprintf(file, "PLAYER%d_NAME: %s %s %s\n",
                i + 1, game->players[i].first,
                game->players[i].middle,
                game->players[i].last);

        fprintf(file, "PLAYER%d_AGE: %d\n",
                i + 1, game->players[i].age);

        fprintf(file, "PLAYER%d_SCORE: %d\n",
                i + 1, game->players[i].score);
    }

    fprintf(file, "BOARD:\n");

    for (r = 0; r < ROWS; r++) {
        for (c = 0; c < COLS; c++) {

            if (game->board[r][c] == ' ')
                fprintf(file, ". ");
            else
                fprintf(file, "%c ", game->board[r][c]);
        }

        fprintf(file, "\n");
    }

    if (fclose(file) != 0)
        return SAVE_IO_ERROR;

    return SAVE_OK;
}

/* Load a saved game */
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

    if (ok == 0)
        return SAVE_CORRUPT;

    *game = loaded;

    return SAVE_OK;
}

/* Check if a save file exists */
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

/* Check if there are any saved games */
int hasSavedGames(void)
{
    int id;

    for (id = 1000; id <= 9999; id++) {
        if (saveExists(id))
            return 1;
    }

    return 0;
}

/* Delete a saved game */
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

/* Check if an ID exists in a file */
static int isIdListed(const char *listName, int gameId)
{
    char line[LINE_LEN];
    int found = 0;
    FILE *file;

    file = fopen(listName, "r");

    if (file == NULL)
        return 0;

    while (readSaveLine(file, line)) {
        if (atoi(line) == gameId) {
            found = 1;
            break;
        }
    }

    fclose(file);

    return found;
}

/* Add an ID to a file */
static void addId(const char *listName, int gameId)
{
    FILE *file;

    file = fopen(listName, "a");

    if (file == NULL) {
        printf("Warning: could not update %s.\n", listName);
        return;
    }

    fprintf(file, "%d\n", gameId);

    fclose(file);
}

/* Generate a new game ID */
int generateGameId(void)
{
    int start;
    int i;
    int id;

    start = rand() % 9000;

    for (i = 0; i < 9000; i++) {

        id = 1000 + (start + i) % 9000;

        if (saveExists(id) == 0 &&
            isIdListed(USED_IDS_FILE, id) == 0) {

            addId(USED_IDS_FILE, id);

            return id;
        }
    }

    return 0;
}

/* Mark a game as finished */
void markFinished(int gameId)
{
    addId(FINISHED_IDS_FILE, gameId);
}

/* Check if a game is finished */
int isFinished(int gameId)
{
    return isIdListed(FINISHED_IDS_FILE, gameId);
}
