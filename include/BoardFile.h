#pragma once
#include "Grid.h"
#include <string>
#include <vector>

struct BoardData {
    int rows = 0;
    int cols = 0;
    std::vector<std::string> lines;
};

class BoardFile {
public:
    static BoardData read(const std::string& path);
    static void apply(const BoardData& data, Grid& grid);
};