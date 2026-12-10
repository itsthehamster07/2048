#include "gameboard.h"

GameBoard::GameBoard(int boardSize) :
    boardSize{boardSize}
{
    data.reserve(boardSize);

    for(int i = 0; i < boardSize; ++i)
    {
        data[i].reserve(boardSize);
    }
}