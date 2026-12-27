#include <stdio.h>
#include "board.h"
#include "score.h"
#include "input.h"
#include "records.h"

int main(){
    enableColors();
    char board[6][7];
    Game game = {0};
    printHUD(&game);
    isColumnFull(board, 4);
    isBoardFull(board);
    ReadPlayer(&game.players[0], 1);
    ReadPlayer(&game.players[1], 2);
    playGame(&game);
    linevalue(4);
    countline(&game, 0, 0, 0, 1, 'X');
    playerScore(&game, 'X');
    updateScores(&game);
    undoMove(&game);
    redoMove(&game);
    restartGame(&game);
    isValidColumn(&game, 4);
    computerColumn(&game);
    recordMatch(1, "PVP", "Alice", 25, 10, "Bob", 30, 8);
    queriesMenu();
    return 0;

}
