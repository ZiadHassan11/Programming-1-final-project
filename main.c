#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "game.h"
#include "board.h"
#include "input.h"
#include "records.h"
#include "menu.h"

#define YELLOW "\033[33m"
#define BLUE   "\033[34m"
#define RESET  "\033[0m"
int main(void)
{
    Game game;
    int choice;

    enableColors();
    srand((unsigned)time(NULL));

    while (1) {
        ShowMainMenu();
        choice = readIntInRange(YELLOW "Please select an option[1-6]: "RESET, 1, 6);
        switch (choice) {
            case 1:
                newGame(&game, 0); /*PvP*/
                playGame(&game); 
                break;
            case 2:
                newGame(&game, 1); /*PvC*/
                playGame(&game); 
                break;
            case 3:
               if (loadSavedGame(&game))
                playGame(&game);
                break;
            case 4:
                queriesMenu();
                break;
            case 5:
                showHowToPlay();
                break;
            case 6:
                printf("Exiting the game. Goodbye!\n");
                return 0;
        }
    }
}
