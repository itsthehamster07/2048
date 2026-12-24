#include "tuirunner.h"
#include "gameboard.h"

#include <string>
#include <unordered_map>
#include <vector>
#include <iostream>

const std::unordered_map<char, Directions> TuiRunner::inputMap = 
{
    {'r', Directions::Right},
    {'u', Directions::Up},
    {'l', Directions::Left},
    {'d', Directions::Down},
};

char TuiRunner::lowerFirstLetter(char input)
{
    if(input >= 'A' && input <= 'Z')
    {
        return input + 32;
    } else
    {
        return input;
    }
}

void TuiRunner::startLoop(GameBoard * game)
{
    std::cout << "\x1b[2J\x1b[H"
        "Welcome to 2048!\n"
        "Press 'R', 'U', 'L', or 'D' to move right, up, left, or down "
        "respectively.\n"
        "Press 'Q' to quit.\n";
    
    std::string userInput = "";

    game->makeNewRandom();
    game->print();
    
    while(userInput[0] != 'q')
    {
        getline(std::cin, userInput);

        char firstLetter = lowerFirstLetter(userInput[0]);

        if(inputMap.find(firstLetter) == inputMap.end())
        {
            std::cout << "Invalid input!" << std::endl;
            continue;
        }
        
        Directions specifiedDirection = inputMap.at(firstLetter);
        
        game->move(specifiedDirection);
        game->makeNewRandom();

        if(game->isGameOver())
        {
            endGame(game);
            return;
        }

        game->print();
        continue;
    }
}

void TuiRunner::endGame(GameBoard * game)
{
    game->print();

    std::cout << "Game over!" << std::endl;
}