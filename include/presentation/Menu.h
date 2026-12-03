#pragma once
#include "metier/Game.h"
#include "metier/GameSettings.h"
#include <stdexcept>
#include <string>

// Thrown when the input is closed (Ctrl+D / Ctrl+Z) during a question.
// main() catches it and stops cleanly (no std::exit in the middle of the program).
class InputClosed : public std::runtime_error {
public:
    InputClosed() : std::runtime_error("no more input") {}
};

// Presentation layer: asks the player questions in the console and checks the answers.
// It does not build the board itself: it fills GameSettings and gives them to GameFactory.
class Menu {
public:
    // Asks the rule, the mode, the file or the size, and the wrap option, then builds the
    // game with GameFactory. In file mode, asks the path again while the file is wrong.
    // settings receives the answers (settings.filePath is the loaded file in file mode).
    static Game createGame(GameSettings& settings);

    static RuleChoice chooseRule();
    static StartMode chooseMode();
    static void chooseSize(int& rows, int& cols);
    static bool chooseWrap();
    static std::string chooseFilePath();
    static int chooseDelayMs();
    static int chooseMaxGenerations();

private:
    // Asks until the player types a whole number between min and max.
    static int askNumber(const std::string& question, int min, int max);
};
