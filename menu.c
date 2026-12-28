#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include "board.h"
#include "input.h"
#include "game.h"
#include "menu.h"
#include <time.h>

void ShowMainMenu() {
    printf("Welcome to the Game!\n");
    printf("1. Start Player vs Player\n");
    printf("2. Start Player vs Computer\n");
    printf("3. Load Game\n");
    printf("4. View Leaderboards\n");
    printf("5. How to Play\n");
    printf("6. Exit\n");
}
void startNewGame(int vsComputer) {
    Game game = {0};                 /* everything starts at 0 or empty */

    game.id = 1;                     /* temporary until save.c is ready */
    game.vsComputer = vsComputer;
    game.turn = 1;                   /* Player 1 starts */
    initializeBoard(game.board);

    time_t now = time(NULL);         /* real start time */
    strftime(game.startTime, sizeof game.startTime,
             "%Y-%m-%d %H:%M:%S", localtime(&now));

    ReadPlayer(&game.players[0], 1);
    if (vsComputer)
        strcpy(game.players[1].first, "Computer");
    else
        ReadPlayer(&game.players[1], 2);

    playGame(&game);
}
void LoadSavedGame() {
    // Load game logic (not implemented here) 
}
void showHowToPlay() {
    printf("How to Play:\n");
    printf("1. Players take turns to place their marks on the board.\n");
    printf("2. The game ends when the board is full(not as a usual connect4 game).\n");
    printf("3.The points are calculated based on the following rules:\n");
    printf("4 in a row, column, or diagonal: 100 points\n");
    printf("5 in a row, column, or diagonal: 150 points\n");
    printf("6 in a row, column, or diagonal: 200 points\n");
    printf("4. The player with the highest score at the end of the game wins if the score of both players is tied the game ends in a draw.\n");
}
void runMenu() {
    int choice;
    do {
        ShowMainMenu();
        printf("Enter your choice: ");
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                startNewGame(0); // Player vs Player
                break;
            case 2:
                startNewGame(1); // Player vs Computer
                break;
            case 3:
                LoadSavedGame();
                break;
            case 4:
                // View Leaderboards logic (not implemented here)
                break;
            case 5:
                showHowToPlay();
                break;
            case 6:
                printf("Exiting the game. Goodbye!\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 6);
}