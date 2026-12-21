#include <iostream>

#include "gameboard.h"
#include "constants.h"

#include <cstdlib>
#include <ctime>

int main()
{
    std::srand(std::time(nullptr));

    std::cout << "Hello, from 2048!\n";

    GameBoard game = GameBoard(BOARD_SIZE);

    game.print();

    game.makeNewRandom();

    game.print();

    game.move(Directions::Right);

    game.print();
}
