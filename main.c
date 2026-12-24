#include <stdio.h>
#include "board.h"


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
    return 0;
}
