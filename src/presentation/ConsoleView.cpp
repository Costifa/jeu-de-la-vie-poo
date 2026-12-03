#include "presentation/ConsoleView.h"
#include <iostream>

void ConsoleView::clearScreen() { std::cout << "\033[H\033[J"; }

void ConsoleView::printHeader(const Game& game) {
    std::cout << game.rule().name() << "  Generation " << game.generation()
              << "  Alive: " << game.grid().aliveCount()
              << "  Max alive: " << game.maxAlive() << "\n";
}

void ConsoleView::printGrid(const Grid& grid) {
    for (int r = 0; r < grid.rows(); r++) {
        for (int c = 0; c < grid.cols(); c++) {
            const Cell& cell = grid.cell(r, c);
            // 1 = alive (green), 0 = dead (grey), 3 / 2 = alive / dead obstacle (yellow);
            // the character comes from the state of the cell (polymorphism)
            const char* color = cell.isObstacle() ? "\033[93m"
                                : cell.isAlive()  ? "\033[92m"
                                                  : "\033[90m";
            if (c > 0) std::cout << ' ';  // same layout as the board files: "0 1 0"
            std::cout << color << cell.symbol() << "\033[0m";
        }
        std::cout << '\n';
    }
}

void ConsoleView::show(const Simulation& simulation) {
    clearScreen();
    printHeader(simulation.game());
    printGrid(simulation.game().grid());
    std::cout << std::flush;
}

void ConsoleView::printEnd(const Simulation& simulation) {
    int generation = simulation.game().generation();
    switch (simulation.state()) {
        case SimulationState::Extinct:
            std::cout << "Everything died at generation " << generation << ".\n";
            break;
        case SimulationState::Stable:
            std::cout << "Stable at generation " << generation << ".\n";
            break;
        case SimulationState::LimitReached:
            std::cout << "Limit of " << simulation.maxGenerations() << " generations reached.\n";
            break;
        case SimulationState::Running:
            break;
    }
    std::cout << "Maximum alive cells: " << simulation.game().maxAlive() << "\n";
    if (simulation.savesIterations())
        std::cout << "Iterations saved in " << simulation.outputFolder() << "/\n";
}
