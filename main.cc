#include <iostream>

#include "gameboard.h"
#include "constants.h"

#include <cstdlib>
#include <ctime>

#include <string>

int main()
{
    std::srand(std::time(nullptr));

    std::cout << "Hello, from 2048!\n";

    GameBoard game = GameBoard(BOARD_SIZE);

    std::string userInput = "";

    // game.makeNewRandom();
    // game.print();
    // game.move(Directions::Left);
    // game.print();

    while(userInput != "q")
    {
        game.makeNewRandom();
        game.print();
        getline(std::cin, userInput);

        if(userInput == "right")
        {
            game.move(Directions::Right);
            continue;
        }
        if(userInput == "up")
        {
            game.move(Directions::Up);
            continue;
        }
        if(userInput == "left")
        {
            game.move(Directions::Left);
            continue;
        }
        if(userInput == "down")
        {
            game.move(Directions::Down);
            continue;
        }
    }
}
