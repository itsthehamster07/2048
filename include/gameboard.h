#pragma once

#include <vector>
#include <memory>

#include "piece.h"
#include "headertoendallheaders.h"

class GameBoard
{
private:
    const int boardSize;

    std::vector<Coordinate> emptySpots;

    std::vector<std::vector<std::shared_ptr<Piece>>> data;
public:
    GameBoard(int boardSize);

    void print();

    int makeNewRandom();
};