#pragma once
#include "donnees/BoardFile.h"
#include "metier/Grid.h"

// Business layer: converts between a Grid (objects) and BoardData (numbers read
// from / written to a file). The data layer never sees a Grid.
class BoardConverter {
public:
    static Grid toGrid(const BoardData& data, bool wrap);
    static BoardData toData(const Grid& grid);
};
