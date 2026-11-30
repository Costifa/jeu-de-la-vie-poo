#include "Game.h"

Game::Game(int rows, int cols)
    : grid_(rows, cols), generation_(0) {}

Grid& Game::grid() { return grid_; }
const Grid& Game::grid() const { return grid_; }

int Game::generation() const { return generation_; }

void Game::step() {
    Grid next(grid_.rows(), grid_.cols());

    for (int r = 0; r < grid_.rows(); r++) {
        for (int c = 0; c < grid_.cols(); c++) {
            int n = grid_.countNeighbors(r, c);
            bool alive = grid_.isAlive(r, c);

            if (alive && (n == 2 || n == 3)) {
                next.setAlive(r, c, true);
            } else if (!alive && n == 3) {
                next.setAlive(r, c, true);
            }
        }
    }

    grid_ = next;
    generation_++;
}