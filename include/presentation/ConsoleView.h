#pragma once
#include "metier/Simulation.h"

// Presentation layer for the console: prints the game in the terminal.
// Grid, Game and Simulation do not know std::cout; only this class does.
class ConsoleView {
public:
    static void clearScreen();
    static void printHeader(const Game& game);
    static void printGrid(const Grid& grid);
    static void show(const Simulation& simulation);       // clear + header + grid
    static void printEnd(const Simulation& simulation);   // why it stopped, max alive, files
};
