#include "gameboard.h"

#include <iostream>

GameBoard::GameBoard(int boardSize) :
    boardSize{boardSize}
{
    data.reserve(boardSize);

    for(int i = 0; i < boardSize; ++i)
    {
        data.push_back({});
        data[i].reserve(boardSize);

        for(int j = 0; j < boardSize; ++j)
        {
            data[i].push_back(nullptr);
        }
    }
}


void GameBoard::print()
{
    for(int i = 0; i < boardSize - 1; ++i)
        {
            std::cout << "--------";
        }

    std::cout << "-\n";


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

        std::cout << '\n';

        for(int i = 0; i < boardSize - 1; ++i)
        {
            std::cout << "--------";
        }

        std::cout << "-\n";
    }
}