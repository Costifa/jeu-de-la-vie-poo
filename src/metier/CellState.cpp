#include "metier/CellState.h"

bool AliveState::isAlive() const { return true; }
char AliveState::symbol() const { return '1'; }
const AliveState& AliveState::instance() {
    static const AliveState state;  // created once, shared by every alive cell
    return state;
}

bool DeadState::isAlive() const { return false; }
char DeadState::symbol() const { return '0'; }
const DeadState& DeadState::instance() {
    static const DeadState state;  // created once, shared by every dead cell
    return state;
}

ObstacleState::ObstacleState(bool alive) : alive_(alive) {}
bool ObstacleState::isAlive() const { return alive_; }
// same values as in the board files: 3 alive obstacle, 2 dead obstacle
char ObstacleState::symbol() const { return alive_ ? '3' : '2'; }
bool ObstacleState::isObstacle() const { return true; }
const ObstacleState& ObstacleState::alive() {
    static const ObstacleState state(true);
    return state;
}
const ObstacleState& ObstacleState::dead() {
    static const ObstacleState state(false);
    return state;
}
