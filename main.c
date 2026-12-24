#include <stdio.h>
#include "board.h"
#include "score.h"

int main(){
    enableColors();
    char board[6][7];
    Game game = {0};
    printHUD(&game);
    initializeBoard(board);
    dropPiece(board, 4, 'X');
    dropPiece(board, 4, 'O');
    dropPiece(board, 4, 'X');
    printBoard(board);
    isColumnFull(board, 4);
    isBoardFull(board);
    AnnounceWinner(&game, 1);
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
