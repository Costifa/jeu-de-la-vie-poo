#include "metier/Game.h"
#include <algorithm>
#include <functional>
#include <stdexcept>
#include <thread>
#include <utility>
#include <vector>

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

    // Bonus "parallelisation": the rows are shared between threads. Each thread only
    // reads grid_ (const) and writes its own rows of next, so no lock is needed.
    int threads = threadCount(grid_.rows(), grid_.cols());
    if (threads == 1) {
        computeRows(next, 0, grid_.rows());
    } else {
        std::vector<std::thread> workers;
        int rowsPerThread = (grid_.rows() + threads - 1) / threads;
        for (int first = 0; first < grid_.rows(); first += rowsPerThread) {
            int end = std::min(first + rowsPerThread, grid_.rows());
            workers.emplace_back(&Game::computeRows, this, std::ref(next), first, end);
        }
        for (std::thread& w : workers) w.join();
    }

    grid_ = next;
    generation_++;

    updateMaxAlive();   // counts the new board
}
void Game::computeRows(Grid& next, int firstRow, int endRow) const {
    for (int r = firstRow; r < endRow; r++) {
        for (int c = 0; c < grid_.cols(); c++) {
            int n = grid_.countNeighbors(r, c);
            bool alive = grid_.isAlive(r, c);
            next.setAlive(r, c, rule_->nextState(alive, n));
        }
    }
}

int Game::threadCount(int rows, int cols) {
    // Starting a thread costs more than computing a small board: threads only from 2500 cells.
    if (rows * cols < 2500) return 1;
    int hardware = static_cast<int>(std::thread::hardware_concurrency());  // 0 if unknown
    return std::max(1, std::min({hardware, rows, 8}));
}
