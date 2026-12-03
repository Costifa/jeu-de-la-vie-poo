#pragma once
#include "metier/Game.h"
#include "metier/GameSettings.h"
#include <memory>
#include <string>

// Business layer: builds a ready-to-play Game from the player's settings
// (random board, patterns or board file). It asks nothing and prints nothing.
class GameFactory {
public:
    // Throws std::runtime_error if the board file cannot be read,
    // std::invalid_argument if the size is wrong.
    static Game create(const GameSettings& settings);
    // Folder where the console version saves every run: boards/glider.txt -> glider_out,
    // a random board -> random_out, the patterns -> patterns_out.
    static std::string outputFolder(const GameSettings& settings);
    // Places the known patterns; their position depends on the size of the grid.
    static void placePatterns(Grid& grid);
};
