#include "Cell.h"

Cell::Cell() : state_(&DeadState::instance()) {}

// Polymorphism: the answer depends on the real class of the state.
bool Cell::isAlive() const { return state_->isAlive(); }
char Cell::symbol() const { return state_->symbol(); }

void Cell::setAlive(bool alive) {
    if (alive)
        state_ = &AliveState::instance();
    else
        state_ = &DeadState::instance();
}

const CellState& Cell::state() const { return *state_; }
void Cell::setState(const CellState& state) { state_ = &state; }

// Two cells are equal when they have the same state (states are shared objects).
bool Cell::operator==(const Cell& other) const { return state_ == other.state_; }
