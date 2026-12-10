#pragma once
#include "headertoendallheaders.h"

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

    int combine(Piece & otherPiece);
};