#pragma once
#include "Grid.h"

class Game {
public:
    Game(int rows, int cols);

    Grid& grid();
    const Grid& grid() const;

    void step();
    int generation() const;

private:
    Grid grid_;
    int generation_;
};