#include <stdio.h>
#include "board.h"


int main(){
    enableColors();
    char board[6][7];
    initializeBoard(board);
    dropPiece(board, 4, 'X');
    dropPiece(board, 4, 'O');
    dropPiece(board, 4, 'X');
    printBoard(board);
    return 0;
}
