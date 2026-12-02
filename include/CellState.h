#pragma once

// State of a cell (State pattern). A state has no data, so each concrete state
// exists only once (instance()) and all the cells share it.
// To add a new state later (for example an obstacle), create a new subclass.
class CellState {
public:
    virtual ~CellState() = default;
    virtual bool isAlive() const = 0;
    virtual char symbol() const = 0;  // character used in the console
};

class AliveState : public CellState {
public:
    bool isAlive() const override;
    char symbol() const override;
    static const AliveState& instance();
};

class DeadState : public CellState {
public:
    bool isAlive() const override;
    char symbol() const override;
    static const DeadState& instance();
};
