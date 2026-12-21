#pragma once

#include "gameboard.h"

class TuiRunner
{
private:
public:
    void startLoop(GameBoard * game);
    void endGame();
};