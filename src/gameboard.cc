#include "gameboard.h"
#include "constants.h"

#include <iostream>
#include <cstdlib>
#include <vector>

GameBoard::GameBoard(int boardSize) :
    boardSize{boardSize}
{
    data.reserve(boardSize);

    for(int row = 0; row < boardSize; ++row)
    {
        data.push_back({});
        data[row].reserve(boardSize);

        for(int column = 0; column < boardSize; ++column)
        {
            data[row].push_back(nullptr);
        }
    }
}


void GameBoard::print()
{
    for(int i = 0; i < boardSize; ++i)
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

        std::cout << "|\n";

        for(int i = 0; i < boardSize; ++i)
        {
            std::cout << "--------";
        }

        std::cout << "-\n";
    }
}

std::vector<Coordinate> GameBoard::findEmptySpots()
{
    std::vector<Coordinate> emptySpots;

    for(int row = 0; row < boardSize; ++row)
    {
        for(int column = 0; column < boardSize; ++column)
        {
            if(data[row][column] == nullptr)
            {
                emptySpots.push_back(Coordinate(column, row));
            }
        }
    }

    return emptySpots;
}

int GameBoard::makeNewRandom()
{
    std::vector<Coordinate> emptySpots = findEmptySpots();

    if(emptySpots.size() == 0)
    {
        return 1;
    }

    auto theCoord = emptySpots[std::rand() % emptySpots.size()];

    int valueToInsert = 1;
    bool keepRolling = true;

    while(valueToInsert <= MAX_RANDOM && keepRolling)
    {
        valueToInsert <<= 1;

        keepRolling = std::rand() % 2;
    }

    data[theCoord.y][theCoord.x] = std::make_shared<Piece>(theCoord, valueToInsert);

    return 0;
}