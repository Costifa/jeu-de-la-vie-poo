#include "Cell.h"

Cell::Cell() : state_(&DeadState::instance()) {}

// Polymorphism: the answer depends on the real class of the state.
bool Cell::isAlive() const { return state_->isAlive(); }
char Cell::symbol() const { return state_->symbol(); }

void Cell::setAlive(bool alive) {
    if (state_->isObstacle()) return;  // an obstacle never changes
    if (alive)
        state_ = &AliveState::instance();
    else
        state_ = &DeadState::instance();
}

bool Cell::isObstacle() const { return state_->isObstacle(); }

void Cell::setObstacle(bool alive) {
    if (alive)
        state_ = &ObstacleState::alive();
    else
        state_ = &ObstacleState::dead();
}

void Cell::removeObstacle() {
    if (!isObstacle()) return;
    bool alive = isAlive();
    state_ = &DeadState::instance();  // normal cell again
    setAlive(alive);
}

const CellState& Cell::state() const { return *state_; }
void Cell::setState(const CellState& state) { state_ = &state; }

// Two cells are equal when they have the same state (states are shared objects).
bool Cell::operator==(const Cell& other) const { return state_ == other.state_; }
