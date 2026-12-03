#pragma once
#include "metier/Grid.h"
#include <string>
#include <vector>

class Pattern {
public:
    Pattern(const std::vector<std::string>& rows);

    void placeOn(Grid& grid, int top, int left) const;

    static Pattern glider();
    static Pattern blinker();
    static Pattern lwss();
    static Pattern block();
    static Pattern toad();
    static Pattern beacon();
    static Pattern pulsar();

private:
    std::vector<std::string> rows_;
};