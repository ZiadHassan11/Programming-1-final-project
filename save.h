#ifndef SAVE_H
#define SAVE_H

#include "game.h"

typedef enum {
    SAVE_OK,
    SAVE_EMPTY,
    SAVE_NOT_FOUND,
    SAVE_CORRUPT,
    SAVE_IO_ERROR
} SaveStatus;

SaveStatus saveGame(Game *game);
SaveStatus loadGame(int gameId, Game *game);
SaveStatus deleteSave(int gameId);
int saveExists(int gameId);
int hasSavedGames(void);

int generateGameId(void); /* unique 1000-9999, or 0 if none left */
void markFinished(int gameId);
int isFinished(int gameId);

#endif
