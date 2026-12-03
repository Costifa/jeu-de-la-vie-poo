#include "metier/CellState.h"

bool AliveState::isAlive() const { return true; }
char AliveState::symbol() const { return '#'; }
const AliveState& AliveState::instance() {
    static const AliveState state;  // created once, shared by every alive cell
    return state;
}

bool DeadState::isAlive() const { return false; }
char DeadState::symbol() const { return '.'; }
const DeadState& DeadState::instance() {
    static const DeadState state;  // created once, shared by every dead cell
    return state;
}

ObstacleState::ObstacleState(bool alive) : alive_(alive) {}
bool ObstacleState::isAlive() const { return alive_; }
char ObstacleState::symbol() const { return alive_ ? '@' : 'x'; }
bool ObstacleState::isObstacle() const { return true; }
const ObstacleState& ObstacleState::alive() {
    static const ObstacleState state(true);
    return state;
}
const ObstacleState& ObstacleState::dead() {
    static const ObstacleState state(false);
    return state;
}
