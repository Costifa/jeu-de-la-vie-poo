#pragma once
#include "Game.h"
#include "Rule.h"
#include <memory>

class Menu {
public:
    static std::unique_ptr<Rule> chooseRule();
    static int chooseMode();
    static void setup(Game& game, int mode);
    static Game createGame();
};