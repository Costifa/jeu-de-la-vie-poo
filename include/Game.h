#pragma once
#include "Grid.h"
#include "Rule.h"
#include <memory>

class Game {
public:
    Game(int rows, int cols,
         std::unique_ptr<Rule> rule = std::make_unique<ClassicRule>());

    Grid& grid();
    const Grid& grid() const;
    const Rule& rule() const;

    void step();
    int generation() const;

private:
    Grid grid_;
    int generation_;
    std::unique_ptr<Rule> rule_;
};