#include "piece.h"
#include "headertoendallheaders.h"

Piece::Piece() :
    pos{Coordinate(0, 0)},
    value{2}
{

}

Piece::Piece(Coordinate pos, int value):
    pos{pos},
    value{value}
{
}

Coordinate Piece::getPos()
{
    return pos;
}

int Piece::getValue()
{
    return value;
}

int Piece::combine(std::shared_ptr<Piece> otherPiece)
{
    value += otherPiece->getValue();
    return 0;
}