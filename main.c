#include <stdio.h>
#include "board.h"
#include "score.h"
#include "input.h"
#include "records.h"
#include "game.h"

int main(){
    enableColors();
    Game game = {0};
    isColumnFull(game.board, 4);
    isBoardFull(game.board);
    ReadPlayer(&game.players[0], 1);
    ReadPlayer(&game.players[1], 2);
    playGame(&game);
    updateScores(&game);
    undoMove(&game);
    redoMove(&game);
    restartGame(&game);
    isValidColumn(&game, 4);
    return 0;

}
