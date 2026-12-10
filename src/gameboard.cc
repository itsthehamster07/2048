#include "gameboard.h"

#include <iostream>

GameBoard::GameBoard(int boardSize) :
    boardSize{boardSize}
{
    data.reserve(boardSize);

    for(int i = 0; i < boardSize; ++i)
    {
        data[i].reserve(boardSize);
    }
}


void GameBoard::print()
{
    for(int row = 0; row < boardSize; ++row)
    {
        for(int column = 0; column < boardSize; ++column)
        {
            std::cout << '|';

            if(data[row][column] != nullptr)
            {
                std::cout << data[row][column]->getValue();
            }

            std::cout << '\t';
        }

        std::cout << "\n-------------------------------------------------------------\n";
    }
}