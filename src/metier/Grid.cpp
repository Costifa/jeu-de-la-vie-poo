#include "metier/Grid.h"
#include <random>
#include <stdexcept>
#include <string>

namespace {
// Checked before the vector is built: a 0 x 0 board would make toInside() divide by zero.
int checkSize(int value, const char* name) {
    if (value < 1)
        throw std::invalid_argument(std::string("Grid: ") + name + " must be at least 1");
    return value;
}
}  // namespace

Grid::Grid(int rows, int cols, bool wrap)
    : rows_(checkSize(rows, "rows")), cols_(checkSize(cols, "cols")), wrap_(wrap),
      cells_(rows_, std::vector<Cell>(cols_)) {}  // all cells start dead

int Grid::rows() const { return rows_; }
int Grid::cols() const { return cols_; }
bool Grid::wraps() const { return wrap_; }
void Grid::setWrap(bool wrap) { wrap_ = wrap; }

// With wrap, a position outside the board is moved back inside (-1 becomes rows_ - 1).
// Without wrap, a position outside the board does not exist: returns false.
bool Grid::toInside(int& r, int& c) const {
    if (wrap_) {
        r = ((r % rows_) + rows_) % rows_;
        c = ((c % cols_) + cols_) % cols_;
        return true;
    }
    return r >= 0 && r < rows_ && c >= 0 && c < cols_;
}

// Outside the board (without wrap) a cell is dead and cannot be changed.
bool Grid::isAlive(int r, int c) const {
    if (!toInside(r, c)) return false;
    return cells_[r][c].isAlive();
}

void Grid::setAlive(int r, int c, bool alive) {
    if (!toInside(r, c)) return;
    cells_[r][c].setAlive(alive);  // ignored by an obstacle
}

bool Grid::isObstacle(int r, int c) const {
    if (!toInside(r, c)) return false;
    return cells_[r][c].isObstacle();
}

void Grid::setObstacle(int r, int c, bool alive) {
    if (!toInside(r, c)) return;
    cells_[r][c].setObstacle(alive);
}

void Grid::removeObstacle(int r, int c) {
    if (!toInside(r, c)) return;
    cells_[r][c].removeObstacle();
}

const Cell& Grid::cell(int r, int c) const { return cells_.at(r).at(c); }  // at() checks the bounds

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
            cells_[r][c] = Cell();  // dead normal cell (obstacles are removed too)
}
