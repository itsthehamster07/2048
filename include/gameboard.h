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


    std::vector<Coordinate> findEmptySpots();
public:
    GameBoard(int boardSize);

    void print();

    int makeNewRandom();
};