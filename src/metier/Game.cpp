#include "metier/Game.h"
#include <algorithm>
#include <stdexcept>
#include <utility>

Game::Game(int rows, int cols, std::unique_ptr<Rule> rule)
    : Game(Grid(rows, cols), std::move(rule)) {}

Game::Game(const Grid& grid, std::unique_ptr<Rule> rule)
    : grid_(grid), generation_(0), maxAlive_(0), rule_(std::move(rule)) {
    if (!rule_) throw std::invalid_argument("Game: the rule cannot be null");
}

Grid& Game::grid() { return grid_; }
const Grid& Game::grid() const { return grid_; }
const Rule& Game::rule() const { return *rule_; }

int Game::generation() const { return generation_; }
int Game::maxAlive() const {
    int count = grid_.aliveCount();
    return std::max(maxAlive_, count);
}

void Game::updateMaxAlive() {
    int count = grid_.aliveCount();
    if (count > maxAlive_) {
        maxAlive_ = count;
    }
}

void Game::step() {
    updateMaxAlive();   // counts the board before this step (includes the starting board)

    // Copy of the board: same size, same wrap option and same obstacles.
    // setAlive() below does nothing on an obstacle, so obstacles never change.
    Grid next = grid_;

    for (int r = 0; r < grid_.rows(); r++) {
        for (int c = 0; c < grid_.cols(); c++) {
            int n = grid_.countNeighbors(r, c);
            bool alive = grid_.isAlive(r, c);
            next.setAlive(r, c, rule_->nextState(alive, n));
        }
    }

    grid_ = next;
    generation_++;

    updateMaxAlive();   // counts the new board
}