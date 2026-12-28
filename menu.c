#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include "board.h"
#include "input.h"
#include "game.h"
#include "menu.h"
#include "time.h"
#include "score.h"
#include "records.h"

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
void queriesMenu(void)
{
    int choice;
    while (1) {
        printf("\n1) Leaderboard\n2) Search player\n3) Highest score\n"
               "4) Recent matches\n0) Back\n");
        choice = readIntInRange("Choice: ", 0, 4);
        switch(choice) {
            case 0:
                return;
            case 1:
                showLeaderboard();
                break;
            case 2:
                searchPlayer();
                break;
            case 3:
                showHighestScore();
                break;
            case 4:
                showRecentMatches();
                break; 
        }
    }
}