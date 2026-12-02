#include "CellState.h"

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
