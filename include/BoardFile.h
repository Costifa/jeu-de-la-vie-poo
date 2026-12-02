#pragma once
#include "Grid.h"
#include <string>
#include <vector>

// Content of a board file: the size and one value (0 = dead, 1 = alive) per cell.
struct BoardData {
    int rows = 0;
    int cols = 0;
    std::vector<std::vector<int>> cells;
};

// Reads and writes boards in the teacher's format:
//   first line : rows cols
//   then       : rows lines of cols values, 0 or 1, separated by spaces
class BoardFile {
public:
    static BoardData read(const std::string& path);
    static void apply(const BoardData& data, Grid& grid);
    static void write(const Grid& grid, const std::string& path);
};
