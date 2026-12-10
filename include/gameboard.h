#pragma once

#include <array>
#include <memory>

#include "piece.h"
#include "headertoendallheaders.h"

class GameBoard
{
private:
    const int boardSize;

    std::array<std::array<std::unique_ptr<Piece>, boardSize>, boardSize> data;
public:
};