#ifndef SAVE_H
#define SAVE_H

#include "types.h"

typedef enum {
    SAVE_OK,
    SAVE_EMPTY,
    SAVE_NOT_FOUND,
    SAVE_CORRUPT,
    SAVE_IO_ERROR
} SaveStatus;

SaveStatus saveGame(const Game *game);
SaveStatus loadGame(int gameId, Game *game);
int saveExists(int gameId);
int hasSavedGames(void);
SaveStatus deleteSave(int gameId);

#endif
