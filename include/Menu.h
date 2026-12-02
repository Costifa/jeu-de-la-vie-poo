#pragma once
#include "Game.h"
#include "Rule.h"
#include <memory>
#include <string>

class Menu {
public:
    static std::unique_ptr<Rule> chooseRule();
    static int chooseMode();
    static void chooseSize(int& rows, int& cols);
    static int chooseDelayMs();
    static int chooseMaxGenerations();
    static void setup(Game& game, int mode);
    static Game createGame();

private:
    // Asks until the player types a whole number between min and max.
    static int askNumber(const std::string& question, int min, int max);
};
