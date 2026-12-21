#pragma once

#include <vector>
#include <memory>

#include "piece.h"
#include "headertoendallheaders.h"

class GameBoard
{
private:
    const int boardSize;

    std::vector<std::vector<std::shared_ptr<Piece>>> data;

    int emptySpotCount;

    std::vector<Coordinate> findEmptySpots();

    Coordinate getFirstCoordinateFromDir(Directions direction);
public:
    GameBoard(int boardSize);

    void print();

    Coordinate makeNewRandom();

    int move(Directions direction);

    bool full();
};