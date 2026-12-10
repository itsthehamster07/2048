#include <iostream>

#include "gameboard.h"

#include <cstdlib>
#include <ctime>

int main()
{
    std::srand(std::time(nullptr));

    std::cout << "Hello, from 2048!\n";

    GameBoard game = GameBoard(4);

    game.print();

    game.makeNewRandom();

    game.print();
}
