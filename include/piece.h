#pragma once
#include "headertoendallheaders.h"

#include <memory>

class Piece
{
private:
    Coordinate pos;

    int value;
public:
    Piece();
    
    Piece(Coordinate pos, int value);

    Coordinate getPos();
    
    int getValue();

    int combine(std::shared_ptr<Piece> otherPiece);
};