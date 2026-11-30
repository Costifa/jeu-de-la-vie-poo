#pragma once
#include <vector>

class Grid {
public:
    Grid(int rows, int cols);

    int rows() const;
    int cols() const;

    bool isAlive(int r, int c) const;
    void setAlive(int r, int c, bool alive);
    int countNeighbors(int r, int c) const;
    void print() const;
        bool operator==(const Grid& other) const;
    int aliveCount() const;
        void randomize(double density);
    void randomize(double density);
private:
    int rows_;
    int cols_;
    std::vector<std::vector<bool>> cells_;
};