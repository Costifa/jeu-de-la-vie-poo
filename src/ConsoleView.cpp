#include "ConsoleView.h"
#include <iostream>

void ConsoleView::printHeader(const Game& game) {
    std::cout << game.rule().name() << "  Generation " << game.generation()
              << "  Alive: " << game.grid().aliveCount()
              << "  Max alive: " << game.maxAlive() << "\n";
}

void ConsoleView::printGrid(const Grid& grid) {
    for (int r = 0; r < grid.rows(); r++) {
        for (int c = 0; c < grid.cols(); c++) {
            const Cell& cell = grid.cell(r, c);
            // yellow for obstacles, green for alive cells, grey for dead cells;
            // the character comes from the state of the cell (polymorphism)
            const char* color = cell.isObstacle() ? "\033[93m"
                                : cell.isAlive()  ? "\033[92m"
                                                  : "\033[90m";
            std::cout << color << cell.symbol() << "\033[0m";
        }
        std::cout << '\n';
    }
}
