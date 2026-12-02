#include "Game.h"
#include <algorithm>
#include <utility>

Game::Game(int rows, int cols, std::unique_ptr<Rule> rule)
    : grid_(rows, cols), generation_(0), maxAlive_(0), rule_(std::move(rule)) {}

Grid& Game::grid() { return grid_; }
const Grid& Game::grid() const { return grid_; }
const Rule& Game::rule() const { return *rule_; }

int Game::generation() const { return generation_; }
int Game::maxAlive() const {
    int count = grid_.aliveCount();
    return std::max(maxAlive_, count);
}

void Game::updateMaxAlive() {
    int count = 0;
    for (int r = 0; r < grid_.rows(); r++) {
        for (int c = 0; c < grid_.cols(); c++) {
            if (grid_.isAlive(r, c)) {
                count++;
            }
        }
    }
    if (count > maxAlive_) {
        maxAlive_ = count;
    }
}

void Game::step() {
    updateMaxAlive();   // counts the board before this step (includes the starting board)

    Grid next(grid_.rows(), grid_.cols());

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