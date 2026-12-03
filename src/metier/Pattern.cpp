#include "metier/Pattern.h"

Pattern::Pattern(const std::vector<std::string>& rows) : rows_(rows) {}

void Pattern::placeOn(Grid& grid, int top, int left) const {
    for (size_t r = 0; r < rows_.size(); r++) {
        for (size_t c = 0; c < rows_[r].size(); c++) {
            if (rows_[r][c] == '#') {
                grid.setAlive(top + (int)r, left + (int)c, true);
            }
        }
    }
}

Pattern Pattern::glider() {
    return Pattern({".#.",
                    "..#",
                    "###"});
}

Pattern Pattern::blinker() {
    return Pattern({"###"});
}

Pattern Pattern::lwss() {
    return Pattern({".####",
                    "#...#",
                    "....#",
                    "#..#."});
}

Pattern Pattern::block() {
    return Pattern({"##",
                    "##"});
}

Pattern Pattern::toad() {
    return Pattern({".###",
                    "###."});
}

Pattern Pattern::beacon() {
    return Pattern({"##..",
                    "##..",
                    "..##",
                    "..##"});
}

Pattern Pattern::pulsar() {
    return Pattern({"..###...###..",
                    ".............",
                    "#....#.#....#",
                    "#....#.#....#",
                    "#....#.#....#",
                    "..###...###..",
                    ".............",
                    "..###...###..",
                    "#....#.#....#",
                    "#....#.#....#",
                    "#....#.#....#",
                    ".............",
                    "..###...###.."});
}