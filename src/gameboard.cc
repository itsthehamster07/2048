#include "gameboard.h"
#include "constants.h"

#include <iostream>
#include <cstdlib>
#include <vector>
#include <queue>

GameBoard::GameBoard(int boardSize) :
    boardSize{boardSize},
    emptySpotCount{boardSize * boardSize}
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

Coordinate GameBoard::makeNewRandom()
{
    if(emptySpotCount <= 0)
    {
        return Coordinate(-1, -1);
    }

    std::vector<Coordinate> emptySpots = findEmptySpots();

    auto theCoord = emptySpots[std::rand() % emptySpots.size()];

    int valueToInsert = 1;
    bool keepRolling = true;

    while(valueToInsert < MAX_RANDOM && keepRolling)
    {
        valueToInsert <<= 1;

        keepRolling = std::rand() % 2;
    }

    data[theCoord.y][theCoord.x] = 
        std::make_shared<Piece>(theCoord, valueToInsert);
    
    --emptySpotCount;

    return theCoord;
}

Coordinate GameBoard::getFirstCoordinateFromDir(Directions direction)
{
    switch(direction)
    {
        case Directions::Right:
            return Coordinate(boardSize - 1, 0);
        case Directions::Up:
            return Coordinate(0, 0);
        case Directions::Left:
            return Coordinate(0, 0);
        case Directions::Down:
            return Coordinate(0, boardSize - 1);
    }
}

int GameBoard::move(Directions direction)
{
    //put each row/column into a stack, then remove to calculate combinations

    std::queue<std::shared_ptr<Piece>> pieceQueue;

    Coordinate currentCoord = Coordinate(0, 0);
    
    for(int rowColRem = 0; rowColRem < boardSize; ++rowColRem)
    {
        switch(direction)
        {
            case Directions::Right:
                currentCoord = Coordinate(boardSize - 1, rowColRem);
                break;
            case Directions::Up:
                currentCoord = Coordinate(rowColRem, 0);
                break;
            case Directions::Left:
                currentCoord = Coordinate(0, boardSize - rowColRem - 1);
                break;
            case Directions::Down:
                currentCoord = 
                    Coordinate(boardSize - rowColRem - 1, boardSize - 1);
                break;
        }


        // add to the stack
        for(int i = 0; i < boardSize; ++i)
        {
            if(data[currentCoord.y][currentCoord.x] != nullptr)
            {
                pieceQueue.push(data[currentCoord.y][currentCoord.x]);
            }

            switch(direction)
            {
                case Directions::Right:
                    --currentCoord.x;
                    break;
                case Directions::Up:
                    ++currentCoord.y;
                    break;
                case Directions::Left:
                    ++currentCoord.x;
                    break;
                case Directions::Down:
                    --currentCoord.y;
                    break;
            }
        }

        switch(direction)
        {
            case Directions::Right:
                currentCoord = Coordinate(boardSize - 1, rowColRem);
                break;
            case Directions::Up:
                currentCoord = Coordinate(rowColRem, 0);
                break;
            case Directions::Left:
                currentCoord = Coordinate(0, boardSize - rowColRem - 1);
                break;
            case Directions::Down:
                currentCoord = 
                    Coordinate(boardSize - rowColRem - 1, boardSize - 1);
                break;
        }

        // replace the row or column
        for(int i = 0; i < boardSize; ++i)
        {   
            if(pieceQueue.empty())
            {
                data[currentCoord.y][currentCoord.x] = nullptr;
            } else
            {
                int value = pieceQueue.front()->getValue();
                data[currentCoord.y][currentCoord.x] = pieceQueue.front();
                pieceQueue.pop();

                if(!pieceQueue.empty() && 
                    pieceQueue.front()->getValue() == value)
                {
                    data[currentCoord.y][currentCoord.x]->
                        combine(pieceQueue.front());
                    
                    pieceQueue.pop();

                    ++emptySpotCount;
                }
            }

            switch(direction)
            {
                case Directions::Right:
                    --currentCoord.x;
                    break;
                case Directions::Up:
                    ++currentCoord.y;
                    break;
                case Directions::Left:
                    ++currentCoord.x;
                    break;
                case Directions::Down:
                    --currentCoord.y;
                    break;
            }
        }
    }

    return 1;
}

bool GameBoard::full()
{
    return emptySpotCount == 0;
}