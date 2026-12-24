#pragma once

#include "gameboard.h"
#include "headertoendallheaders.h"

#include <unordered_map>
#include <string>

class TuiRunner
{
private:
    const static std::unordered_map<char, Directions> inputMap;

    char lowerFirstLetter(char input);
public:
    void startLoop(GameBoard * game);
    void endGame(GameBoard * game);
};