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
    static bool chooseWrap();
    static void setup(Game& game, int mode);
    static Game createGame();
    // Same as createGame(); filePath receives the loaded file (empty for modes 1 and 2).
    static Game createGame(std::string& filePath);
    // Builds a game from a board file with the Classic rule, without any question.
    // Throws std::runtime_error if the file cannot be read.
    static Game createGameFromFile(const std::string& path, bool wrap);

private:
    // Asks until the player types a whole number between min and max.
    static int askNumber(const std::string& question, int min, int max);
};
