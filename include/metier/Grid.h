#pragma once
#include "metier/Cell.h"
#include <vector>

class Grid {
public:
    // wrap = false: the borders are walls (border cells have fewer neighbours).
    // wrap = true : the edges are connected (left touches right, top touches bottom).
    // Throws std::invalid_argument if rows or cols is smaller than 1.
    Grid(int rows, int cols, bool wrap = false);

    int rows() const;
    int cols() const;
    bool wraps() const;
    void setWrap(bool wrap);

    bool isAlive(int r, int c) const;
    void setAlive(int r, int c, bool alive);
    int countNeighbors(int r, int c) const;

    // Obstacles (bonus): cells that keep their state for the whole game.
    bool isObstacle(int r, int c) const;
    void setObstacle(int r, int c, bool alive);
    void removeObstacle(int r, int c);

    // Read-only access to one cell (used by the display classes).
    // Throws std::out_of_range if (r, c) is outside the board.
    const Cell& cell(int r, int c) const;

    bool operator==(const Grid& other) const;
    int aliveCount() const;
    void randomize(double density);
    void clear();

private:
    bool toInside(int& r, int& c) const;

    int rows_;
    int cols_;
    bool wrap_;
    std::vector<std::vector<Cell>> cells_;
};