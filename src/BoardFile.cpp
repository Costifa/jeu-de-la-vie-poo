#include "BoardFile.h"
#include <fstream>
#include <stdexcept>

BoardData BoardFile::read(const std::string& path) {
    std::ifstream in(path);
    if (!in) throw std::runtime_error("Cannot open file: " + path);

    BoardData data;
    if (!(in >> data.rows >> data.cols) || data.rows < 1 || data.cols < 1 ||
        data.rows > 100 || data.cols > 200)
        throw std::runtime_error("Invalid size on the first line");

    for (int r = 0; r < data.rows; r++) {
        std::string line;
        if (!(in >> line)) throw std::runtime_error("Not enough rows in the file");
        if (static_cast<int>(line.size()) != data.cols)
            throw std::runtime_error("A row has the wrong length");
        data.lines.push_back(line);
    }
    return data;
}

void BoardFile::apply(const BoardData& data, Grid& grid) {
    for (int r = 0; r < data.rows; r++)
        for (int c = 0; c < data.cols; c++)
            if (data.lines[r][c] == '#') grid.setAlive(r, c, true);
}