#include "gameboard.h"
#include "constants.h"

#include <iostream>
#include <cstdlib>
#include <vector>
#include <queue>
#include <set>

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

    //flip a coin. if heads, value ^= 2 and roll again. 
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

int GameBoard::move(Directions direction)
{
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


        // add existing values to the queue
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
                // Move the value to the new place. If next value is the same,
                // combine them and remove it from the queue.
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

bool GameBoard::isGameOver()
{
    if(!full())
    {
        return false;
    }

    std::set<std::shared_ptr<Piece>> visited;
    std::queue<std::shared_ptr<Piece>> tilesToVisit;

    tilesToVisit.push(data[0][0]);

    std::shared_ptr<Piece> current;
    std::vector<Coordinate> neighbors = {};

    while(!tilesToVisit.empty())
    {
        current = tilesToVisit.front();
        tilesToVisit.pop();
        visited.insert(current);

        Coordinate currCoord = current->getPos();

        neighbors.push_back(Coordinate(currCoord.x, currCoord.y + 1));
        neighbors.push_back(Coordinate(currCoord.x + 1, currCoord.y));
        neighbors.push_back(Coordinate(currCoord.x, currCoord.y + 1));
        neighbors.push_back(Coordinate(currCoord.x - 1, currCoord.y));


        for(auto neighbor : neighbors)
        {
            if(
                neighbor.x < 0 || 
                neighbor.x >= boardSize || 
                neighbor.y < 0 || 
                neighbor.y >= boardSize ||
                data[neighbor.y][neighbor.x] == nullptr)
            {
                continue;
            }

            auto thisNeighbor = data[neighbor.y][neighbor.x];

            if(current->getValue() == thisNeighbor->getValue())
            {
                return false;
            }

            if(visited.find(thisNeighbor) == visited.end())
            {
                tilesToVisit.push(thisNeighbor);
            }
        }

        neighbors.clear();
    }

    return true;
}

int GameBoard::size()
{
    return boardSize;
}