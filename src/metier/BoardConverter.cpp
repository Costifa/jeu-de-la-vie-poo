#include "metier/BoardConverter.h"

Grid BoardConverter::toGrid(const BoardData& data, bool wrap) {
    Grid grid(data.rows, data.cols, wrap);
    for (int r = 0; r < data.rows; r++)
        for (int c = 0; c < data.cols; c++) {
            int value = data.cells[r][c];
            if (value >= 2)
                grid.setObstacle(r, c, value == 3);  // 2 dead obstacle, 3 alive obstacle
            else
                grid.setAlive(r, c, value == 1);
        }
    return grid;
}

BoardData BoardConverter::toData(const Grid& grid) {
    BoardData data;
    data.rows = grid.rows();
    data.cols = grid.cols();
    for (int r = 0; r < grid.rows(); r++) {
        std::vector<int> row;
        for (int c = 0; c < grid.cols(); c++) {
            int value = grid.isAlive(r, c) ? 1 : 0;
            if (grid.isObstacle(r, c)) value += 2;  // 2 or 3 for an obstacle
            row.push_back(value);
        }
        data.cells.push_back(row);
    }
    return data;
}
