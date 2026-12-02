#include "BoardFile.h"
#include <fstream>
#include <sstream>
#include <stdexcept>

namespace {

// Reads the next line that is not empty. Returns false at the end of the file.
bool nextLine(std::ifstream& in, std::string& line, int& lineNumber) {
    while (std::getline(in, line)) {
        lineNumber++;
        if (!line.empty() && line.back() == '\r') line.pop_back();  // Windows line ends
        if (line.find_first_not_of(" \t") != std::string::npos) return true;
    }
    return false;
}

}  // namespace

BoardData BoardFile::read(const std::string& path) {
    std::ifstream in(path);
    if (!in) throw std::runtime_error("Cannot open file: " + path);

    std::string line;
    int lineNumber = 0;
    if (!nextLine(in, line, lineNumber))
        throw std::runtime_error("The file is empty: " + path);

    BoardData data;
    std::istringstream first(line);
    std::string extra;
    if (!(first >> data.rows >> data.cols) || (first >> extra))
        throw std::runtime_error("Line 1 must be \"rows cols\" (two whole numbers)");
    if (data.rows < 1 || data.cols < 1 || data.rows > 100 || data.cols > 200)
        throw std::runtime_error("Wrong dimensions " + std::to_string(data.rows) + " x " +
                                 std::to_string(data.cols) +
                                 " (rows must be 1-100 and columns 1-200)");

    for (int r = 0; r < data.rows; r++) {
        if (!nextLine(in, line, lineNumber))
            throw std::runtime_error("Missing lines: expected " + std::to_string(data.rows) +
                                     " rows but found " + std::to_string(r));

        std::istringstream values(line);
        std::vector<int> row;
        std::string value;
        while (values >> value) {
            // 0 dead, 1 alive, and for the obstacles (bonus): 2 dead obstacle, 3 alive obstacle
            if (value != "0" && value != "1" && value != "2" && value != "3")
                throw std::runtime_error("Line " + std::to_string(lineNumber) + ": value \"" +
                                         value + "\" is not 0, 1, 2 or 3");
            row.push_back(value[0] - '0');
        }
        if (static_cast<int>(row.size()) != data.cols)
            throw std::runtime_error("Line " + std::to_string(lineNumber) + " has " +
                                     std::to_string(row.size()) + " values, expected " +
                                     std::to_string(data.cols));
        data.cells.push_back(row);
    }

    if (nextLine(in, line, lineNumber))
        throw std::runtime_error("Wrong dimensions: the file has more than " +
                                 std::to_string(data.rows) + " rows");
    return data;
}

void BoardFile::apply(const BoardData& data, Grid& grid) {
    for (int r = 0; r < data.rows; r++)
        for (int c = 0; c < data.cols; c++)
            if (data.cells[r][c] >= 2)
                grid.setObstacle(r, c, data.cells[r][c] == 3);
            else
                grid.setAlive(r, c, data.cells[r][c] == 1);
}

void BoardFile::write(const Grid& grid, const std::string& path) {
    std::ofstream out(path);
    if (!out) throw std::runtime_error("Cannot write file: " + path);

    out << grid.rows() << " " << grid.cols() << "\n";
    for (int r = 0; r < grid.rows(); r++) {
        for (int c = 0; c < grid.cols(); c++) {
            if (c > 0) out << " ";
            int value = grid.isAlive(r, c) ? 1 : 0;
            if (grid.isObstacle(r, c)) value += 2;  // 2 or 3 for an obstacle
            out << value;
        }
        out << "\n";
    }
}
