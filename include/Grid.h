#pragma once
#include "Cell.h"
#include <vector>

class Grid {
public:
    // wrap = false: the borders are walls (border cells have fewer neighbours).
    // wrap = true : the edges are connected (left touches right, top touches bottom).
    Grid(int rows, int cols, bool wrap = false);

    int rows() const;
    int cols() const;
    bool wraps() const;
    void setWrap(bool wrap);

    bool isAlive(int r, int c) const;
    void setAlive(int r, int c, bool alive);
    int countNeighbors(int r, int c) const;
    void print() const;
    bool operator==(const Grid& other) const;
    int aliveCount() const;
    void randomize(double density);
    void clear();

private:
    int rows_;
    int cols_;
    bool wrap_;
    std::vector<std::vector<Cell>> cells_;
};