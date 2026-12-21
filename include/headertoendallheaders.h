#pragma once

enum class Directions
{
    Right,
    Up,
    Left,
    Down
};

struct Coordinate
{
    int x;
    int y;

    Coordinate(int x, int y) : x{x}, y{y} {};
};