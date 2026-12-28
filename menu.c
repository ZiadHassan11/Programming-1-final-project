#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include "input.h"
#include "game.h"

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
    Game game;
    game.id = 1; // Assign a unique ID for the game
    game.vsComputer = vsComputer;
    game.turn = 0; // Player 1 starts
    memset(game.board, ' ', sizeof(game.board)); // Initialize the board with empty spaces
    strcpy(game.startTime, "2024-06-01 12:00:00"); // Set the start time (example)
    game.undoCount = 0;
    game.redoCount = 0;

    // Initialize players
    strcpy(game.players[0].first, "Player 1");
    strcpy(game.players[1].first, vsComputer ? "Computer" : "Player 2");

    // Start the game loop (not implemented here)
}
void LoadSavedGame() {
    // Load game logic (not implemented here) 
}
void showHowToPlay() {
    printf("How to Play:\n");
    printf("1. Players take turns to place their marks on the board.\n");
    printf("2. The game ends when the board is full(not a as a usual connect4 game).\n");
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