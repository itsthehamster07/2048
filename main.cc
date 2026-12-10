#include <iostream>

#include "gameboard.h"

int main()
{
    std::cout << "Hello, from 2048!\n";

    GameBoard game = GameBoard(4);

    game.print();
}
