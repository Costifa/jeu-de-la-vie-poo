#pragma once

// State of a cell (State pattern). A state has no data that changes, so each
// concrete state exists only once (instance()) and all the cells share it.
// To add a new state, create a new subclass: Game and the rules do not change.
class CellState {
public:
    virtual ~CellState() = default;
    virtual bool isAlive() const = 0;
    virtual char symbol() const = 0;  // character shown in the console: 1 alive, 0 dead (2 / 3 obstacles)
    // An obstacle keeps its state for the whole game (bonus).
    virtual bool isObstacle() const { return false; }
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

// Obstacle cell: alive or dead, but it never changes.
// Only two objects exist: ObstacleState::alive() and ObstacleState::dead().
class ObstacleState : public CellState {
public:
    bool isAlive() const override;
    char symbol() const override;
    bool isObstacle() const override;
    static const ObstacleState& alive();
    static const ObstacleState& dead();

private:
    explicit ObstacleState(bool alive);
    bool alive_;
};
