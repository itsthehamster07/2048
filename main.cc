#include <iostream>

#include "gameboard.h"
#include "constants.h"
#include "tuirunner.h"

#include <cstdlib>
#include <ctime>

#include <string>
#include <unordered_map>

int main()
{
    std::srand(std::time(nullptr));

    std::cout << "Hello, from 2048!\n";

    GameBoard game = GameBoard(BOARD_SIZE);

    TuiRunner runner;

    runner.startLoop(&game);
}
