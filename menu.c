#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include "board.h"
#include "input.h"
#include "game.h"
#include "menu.h"
#include "time.h"

#define BLUE   "\033[34m"
#define RESET  "\033[0m"
#define YELLOW "\033[33m"
#define BRIGHT_CYAN "\033[96m"

void ShowMainMenu() {
    printf(YELLOW
       "============================================================\n"
       "              CONNECT 4 - TOURNAMENT EDITION\n"
       "============================================================\n"
       RESET);
    printf(BRIGHT_CYAN"--- MAIN MENU ---\n"RESET);
    printf(BLUE "[1]" RESET " New game : Start PvP\n" );
    printf(BLUE "[2]" RESET " New game : Start PvC (vs Computer)\n" );
    printf(BLUE "[3]" RESET " Load Game (Enter Game ID)\n" );
    printf(BLUE "[4]" RESET " View Leaderboards\n" );
    printf(BLUE "[5]" RESET " How to Play\n" );
    printf(BLUE "[6]" RESET " Exit\n" );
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
void showHowToPlay() {
    printf("\n\nHow to Play:\n");
    printf("1.Players take turns to place their marks on the board.\n");
    printf("2.The game ends when the board is full(not as a usual connect4 game).\n");
    printf("3.The points are calculated based on the following rules:\n");
    printf("\t4 in a row, column, or diagonal: 100 points\n");
    printf("\t5 in a row, column, or diagonal: 150 points\n");
    printf("\t6 in a row, column, or diagonal: 200 points\n");
    printf("4. The player with the highest score at the end of the game wins if the score of both players is tied the game ends in a draw.\n\n");
    while (1) {
        char choice[8];
        printf(YELLOW "Press [0] to return to the main menu: " RESET "\n\n");
        if (!readLine(choice, sizeof choice) || strcmp(choice, "0") == 0)
            return;
    }
}