#pragma once
#include "metier/Grid.h"
#include "metier/Rule.h"
#include <memory>

// One game: a grid, the rule used to compute the next generation, and the counters.
class Game {
public:
    // Throws std::invalid_argument if rule is null.
    Game(int rows, int cols,
         std::unique_ptr<Rule> rule = std::make_unique<ClassicRule>());
    Game(const Grid& grid, std::unique_ptr<Rule> rule);

    Grid& grid();
    const Grid& grid() const;
    const Rule& rule() const;

    void step();  // computes the next generation
    int generation() const;
    int maxAlive() const;

private:
    void updateMaxAlive();

    Grid grid_;
    int generation_;
    int maxAlive_;
    std::unique_ptr<Rule> rule_;
};
