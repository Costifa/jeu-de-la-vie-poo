#include "metier/GameFactory.h"
#include "donnees/BoardFile.h"
#include "donnees/IterationFiles.h"
#include "metier/BoardConverter.h"
#include "metier/Pattern.h"

Game GameFactory::create(const GameSettings& settings) {
    if (settings.mode == StartMode::File) {
        BoardData data = BoardFile::read(settings.filePath);  // throws if the file is wrong
        return Game(BoardConverter::toGrid(data, settings.wrap), std::make_unique<ClassicRule>());
    }

    Grid grid(settings.rows, settings.cols, settings.wrap);
    if (settings.mode == StartMode::Random)
        grid.randomize(0.3);
    else
        placePatterns(grid);
    return Game(grid, std::make_unique<ClassicRule>());
}

std::string GameFactory::outputFolder(const GameSettings& settings) {
    switch (settings.mode) {
        case StartMode::File:     return IterationFiles::folderFor(settings.filePath);
        case StartMode::Random:   return "random_out";
        case StartMode::Patterns: return "patterns_out";
    }
    return "game_out";
}

void GameFactory::placePatterns(Grid& grid) {
    int rows = grid.rows();
    int cols = grid.cols();
    Pattern::glider().placeOn(grid, 1, 1);
    Pattern::blinker().placeOn(grid, rows - 3, cols / 2 - 1);
    if (rows >= 15 && cols >= 20) {
        Pattern::lwss().placeOn(grid, rows / 2, 2);
        Pattern::block().placeOn(grid, 2, cols - 5);
    }
    // The pulsar is 13 x 13, so these patterns need a bigger board (20 x 40 or more).
    if (rows >= 20 && cols >= 40) {
        Pattern::pulsar().placeOn(grid, 2, cols / 2 - 6);
        Pattern::toad().placeOn(grid, rows / 2 - 3, cols - 10);
        Pattern::beacon().placeOn(grid, rows - 6, cols - 10);
    }
}
