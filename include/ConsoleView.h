#pragma once
#include "Game.h"

// Presentation layer for the console: prints the game in the terminal.
// Grid and Game do not know std::cout; only this class does.
class ConsoleView {
public:
    static void printHeader(const Game& game);
    static void printGrid(const Grid& grid);
};
