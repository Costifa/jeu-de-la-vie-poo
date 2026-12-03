#pragma once
#include <string>
#include <vector>

// Data layer. This file does not know Grid, Game or the console:
// it only turns a text file into numbers (BoardData) and back.

// Content of a board file: the size and one value per cell.
//   0 = dead, 1 = alive, 2 = dead obstacle, 3 = alive obstacle (bonus)
struct BoardData {
    int rows = 0;
    int cols = 0;
    std::vector<std::vector<int>> cells;
};

// Reads and writes boards in the teacher's format:
//   first line : rows cols
//   then       : rows lines of cols values separated by spaces
class BoardFile {
public:
    // Throws std::runtime_error with a clear message if the file is missing or wrong.
    static BoardData read(const std::string& path);
    // Throws std::runtime_error if the file cannot be written.
    static void write(const BoardData& data, const std::string& path);
};
