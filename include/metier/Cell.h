#pragma once
#include "metier/CellState.h"

// One cell of the grid. It only points to its state, so copying a Cell
// (and a Grid) just copies a pointer.
class Cell {
public:
    Cell();  // a new cell is dead

    bool isAlive() const;
    void setAlive(bool alive);  // does nothing on an obstacle
    char symbol() const;

    bool isObstacle() const;
    void setObstacle(bool alive);  // turns the cell into an obstacle (alive or dead)
    void removeObstacle();         // back to a normal cell, keeps alive / dead

    const CellState& state() const;  // read only: the state changes only through the methods above

    bool operator==(const Cell& other) const;

private:
    const CellState* state_;  // never null, points to a shared state
};
