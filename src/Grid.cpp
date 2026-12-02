#include "Grid.h"
#include <iostream>
#include <random>

Grid::Grid(int rows, int cols, bool wrap)
    : rows_(rows), cols_(cols), wrap_(wrap),
      cells_(rows, std::vector<Cell>(cols)) {}  // all cells start dead

int Grid::rows() const { return rows_; }
int Grid::cols() const { return cols_; }
bool Grid::wraps() const { return wrap_; }
void Grid::setWrap(bool wrap) { wrap_ = wrap; }

// With wrap, a position outside the board is moved back inside (-1 becomes rows_ - 1).
// Without wrap, a position outside the board is dead and cannot be changed.
bool Grid::isAlive(int r, int c) const {
    if (wrap_) {
        r = ((r % rows_) + rows_) % rows_;
        c = ((c % cols_) + cols_) % cols_;
    } else if (r < 0 || r >= rows_ || c < 0 || c >= cols_) {
        return false;
    }
    return cells_[r][c].isAlive();
}

void Grid::setAlive(int r, int c, bool alive) {
    if (wrap_) {
        r = ((r % rows_) + rows_) % rows_;
        c = ((c % cols_) + cols_) % cols_;
    } else if (r < 0 || r >= rows_ || c < 0 || c >= cols_) {
        return;
    }
    cells_[r][c].setAlive(alive);
}

int Grid::countNeighbors(int r, int c) const {
    int count = 0;
    for (int dr = -1; dr <= 1; dr++) {
        for (int dc = -1; dc <= 1; dc++) {
            if (dr == 0 && dc == 0) continue;
            // isAlive() handles the borders: wrap-around, or "outside = dead".
            if (isAlive(r + dr, c + dc)) count++;
        }
    }
    return count;
}

void Grid::print() const {
    for (int r = 0; r < rows_; r++) {
        for (int c = 0; c < cols_; c++) {
            const Cell& cell = cells_[r][c];
            // green for alive cells, grey for the others; the character comes from the state
            std::cout << (cell.isAlive() ? "\033[92m" : "\033[90m") << cell.symbol() << "\033[0m";
        }
        std::cout << '\n';
    }
}

bool Grid::operator==(const Grid& other) const {
    return rows_ == other.rows_ && cols_ == other.cols_ && cells_ == other.cells_;
}

int Grid::aliveCount() const {
    int count = 0;
    for (int r = 0; r < rows_; r++)
        for (int c = 0; c < cols_; c++)
            if (cells_[r][c].isAlive()) count++;
    return count;
}

void Grid::randomize(double density) {
    static std::mt19937 rng(std::random_device{}());
    std::uniform_real_distribution<double> dist(0.0, 1.0);
    for (int r = 0; r < rows_; r++)
        for (int c = 0; c < cols_; c++)
            cells_[r][c].setAlive(dist(rng) < density);
}
void Grid::clear() {
    for (int r = 0; r < rows_; r++)
        for (int c = 0; c < cols_; c++)
            cells_[r][c].setAlive(false);
}
