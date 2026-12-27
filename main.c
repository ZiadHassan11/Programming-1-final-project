#include <stdio.h>
#include "board.h"
#include "score.h"

int main(){
    enableColors();
    char board[6][7];
    Game game = {0};
    printHUD(&game);
    isColumnFull(board, 4);
    isBoardFull(board);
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
    return 0;

}
