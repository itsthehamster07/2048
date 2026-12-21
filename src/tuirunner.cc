#include "tuirunner.h"
#include "gameboard.h"

#include <string>
#include <unordered_map>
#include <vector>
#include <iostream>

void TuiRunner::startLoop(GameBoard * game)
{
    std::vector<std::string> acceptableInputs = 
    {
        "q",
        "Q",
        "r",
        "R",
        "l",
        "L",
        "u",
        "U",
        "l",
        "L",
        "d",
        "D"
    };
    std::cout << "\x1b[2J\x1b[H"
        "Welcome to 2048!\n"
        "Press 'R', 'U', 'L', or 'D' to move right, up, left, or down "
        "respectively.\n"
        "Press 'Q' to quit.\n";
    
    std::string userInput = "";

    game->makeNewRandom();
    
    while(userInput != "q" and userInput != "Q")
    {
        getline(std::cin, userInput);

        for(auto it = acceptableInputs.begin(); 
            it != acceptableInputs.end(); 
            ++it)
        {
            if(userInput == *it)
            {
                break;
            }
        }


        game->print();


        if(userInput == "r" or userInput == "U")
        {
            game->move(Directions::Right);
            game->makeNewRandom();
            continue;
        }
        if(userInput == "u" or userInput == "U")
        {
            game->move(Directions::Up);
            game->makeNewRandom();
            continue;
        }
        if(userInput == "l" or userInput == "L")
        {
            game->move(Directions::Left);
            game->makeNewRandom();
            continue;
        }
        if(userInput == "d" or userInput == "D")
        {
            game->move(Directions::Down);
            game->makeNewRandom();
            continue;
        }
    }
}