#pragma once
#include "donnees/IterationFiles.h"
#include "metier/Game.h"
#include <memory>
#include <string>

// Why the simulation is not running any more.
enum class SimulationState {
    Running,       // it can compute the next generation
    Extinct,       // no living cell
    Stable,        // the last generation did not change the grid
    LimitReached   // the maximum number of generations is reached
};

// Business layer: runs a Game until one of the stop conditions of the subject.
// It is used in the same way by the console, the window and the tests.
// If an output folder is given, every generation is saved through the data layer.
class Simulation {
public:
    // outputFolder empty: no iteration files. Otherwise iteration_0.txt is written now.
    // Throws std::invalid_argument if maxGenerations < 1, std::runtime_error if the
    // folder cannot be written.
    Simulation(Game game, int maxGenerations, const std::string& outputFolder = "");

    Game& game();
    const Game& game() const;

    // Computes one generation if the state is Running. Returns true if it did.
    bool step();
    // To call when the player changed the grid (window version): the automaton may
    // evolve again, so Stable and Extinct become Running (the limit stays).
    void gridChanged();

    SimulationState state() const;
    bool isRunning() const;
    int maxGenerations() const;
    bool savesIterations() const;
    std::string outputFolder() const;  // empty if no files are written

private:
    void updateState(const Grid& before);

    Game game_;
    int maxGenerations_;
    SimulationState state_;
    std::unique_ptr<IterationFiles> files_;  // null when no files are written
};
