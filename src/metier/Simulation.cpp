#include "metier/Simulation.h"
#include "metier/BoardConverter.h"
#include <stdexcept>
#include <utility>

Simulation::Simulation(Game game, int maxGenerations, const std::string& outputFolder)
    : game_(std::move(game)), maxGenerations_(maxGenerations), state_(SimulationState::Running) {
    if (maxGenerations < 1)
        throw std::invalid_argument("Simulation: maxGenerations must be at least 1");
    if (!outputFolder.empty()) {
        files_ = std::make_unique<IterationFiles>(outputFolder);
        files_->write(game_.generation(), BoardConverter::toData(game_.grid()));  // iteration_0
    }
    if (game_.grid().aliveCount() == 0) state_ = SimulationState::Extinct;
}

Game& Simulation::game() { return game_; }
const Game& Simulation::game() const { return game_; }

bool Simulation::step() {
    if (state_ != SimulationState::Running) return false;

    Grid before = game_.grid();
    game_.step();
    if (files_) files_->write(game_.generation(), BoardConverter::toData(game_.grid()));
    updateState(before);
    return true;
}

// The order matters: an empty grid is also "the same as before", but Extinct says more.
void Simulation::updateState(const Grid& before) {
    if (game_.grid().aliveCount() == 0)
        state_ = SimulationState::Extinct;
    else if (game_.grid() == before)
        state_ = SimulationState::Stable;
    else if (game_.generation() >= maxGenerations_)
        state_ = SimulationState::LimitReached;
    else
        state_ = SimulationState::Running;
}

void Simulation::gridChanged() {
    if (state_ == SimulationState::LimitReached) return;
    state_ = game_.grid().aliveCount() == 0 ? SimulationState::Extinct : SimulationState::Running;
}

SimulationState Simulation::state() const { return state_; }
bool Simulation::isRunning() const { return state_ == SimulationState::Running; }
int Simulation::maxGenerations() const { return maxGenerations_; }
bool Simulation::savesIterations() const { return files_ != nullptr; }
std::string Simulation::outputFolder() const { return files_ ? files_->folder() : ""; }
