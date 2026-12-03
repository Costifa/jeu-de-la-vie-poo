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

    void step();  // computes the next generation (rows shared between threads on big boards)
    int generation() const;
    int maxAlive() const;

private:
    void updateMaxAlive();
    // Computes rows [firstRow, endRow) of the next generation into next.
    void computeRows(Grid& next, int firstRow, int endRow) const;
    // Number of threads used for a board of this size (1 for small boards).
    static int threadCount(int rows, int cols);

    Grid grid_;
    int generation_;
    int maxAlive_;
    std::unique_ptr<Rule> rule_;
};
