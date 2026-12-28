/* Temporary menu for testing. Replace with your full main menu. */
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "game.h"
#include "board.h"
#include "input.h"

int main(void)
{
    Game game;
    int choice;

    enableColors();
    srand((unsigned)time(NULL)); /* needed for Game IDs and the computer */

    while (1) {
        printf("\n[1] PvP  [2] PvC  [3] Load  [4] Exit\n");
        choice = readIntInRange("Choice: ", 1, 4);
        if (choice == 4)
            return 0;
        if (choice == 3) {
            if (loadSavedGame(&game))
                playGame(&game);
        } else if (newGame(&game, choice == 2)) {
            playGame(&game);
        }
    }
}
