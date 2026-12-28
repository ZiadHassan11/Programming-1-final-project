/* Temporary menu for testing. Replace with your full main menu. */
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
    srand((unsigned)time(NULL)); /* needed for Game IDs and the computer */

    while (1) {
        ShowMainMenu();
        choice = readIntInRange(YELLOW "Please select an option[1-6]: "RESET, 1, 6);
        switch (choice) {
            case 1:
                newGame(&game, 0); // Player vs Player  
                playGame(&game); // Player vs Player
                break;
            case 2:
                newGame(&game, 1); // Player vs Computer
                playGame(&game); // Player vs Computer
                break;
            case 3:
                loadSavedGame(&game);
                playGame(&game); // Load Game
                break;
            case 4:
                //recordsMenu(); // View Leaderboards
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
