#include "metier/Simulation.h"
#include "presentation/CommandLine.h"
#include "presentation/Renderer.h"
#include "presentation/SettingsScreen.h"
#include <exception>
#include <iostream>
#include <optional>
#include <string>

// Window version (SFML). The rules of the game and the stop conditions are in the
// business layer (Simulation); this file only connects it to the Renderer.
//
// Usage:  game_gui.exe                          -> settings screen in the window
//         game_gui.exe boards/glider.txt         -> same screen, file mode already chosen
//         game_gui.exe boards/glider.txt --torus -> same, with the edges connected
namespace {

std::string stateText(const Simulation& simulation, bool paused) {
    switch (simulation.state()) {
        case SimulationState::LimitReached: return "  [LIMIT REACHED]";
        case SimulationState::Stable:       return "  [STABLE]";
        case SimulationState::Extinct:      return "  [EMPTY]";
        case SimulationState::Running:      break;
    }
    return paused ? "  [PAUSED]" : "";
}

}  // namespace

int main(int argc, char* argv[]) {
    try {
        CommandLineOptions options = CommandLine::parse(argc, argv);

        // The settings are chosen in the window, before the game (no question in the terminal).
        GuiSettings settings;
        if (!options.filePath.empty()) {  // a file on the command line fills the screen
            settings.game.mode = StartMode::File;
            settings.game.filePath = options.filePath;
            settings.game.wrap = options.torus;
        }
        SettingsScreen screen(settings);
        std::optional<Game> game = screen.run(settings);
        if (!game) return 0;  // the player closed the settings window

        Simulation simulation(std::move(*game), settings.maxGenerations);  // no iteration files here

        // Smaller cells for big boards so the window fits on the screen.
        const Grid& grid = simulation.game().grid();
        int cellSize = 25;
        while (cellSize > 5 && (grid.cols() * cellSize > 1200 || grid.rows() * cellSize > 750))
            cellSize--;
        Renderer renderer(grid.rows(), grid.cols(), cellSize, settings.delayMs);
        std::cout << "Controls: " << Renderer::controlsHelp() << "\n";

        sf::Clock clock;  // time since the last generation
        while (renderer.isOpen()) {
            // If the player changed the grid, the automaton may evolve again.
            if (renderer.pollEvents(simulation.game().grid())) simulation.gridChanged();

            if (!renderer.isPaused() && simulation.isRunning() &&
                clock.getElapsedTime().asMilliseconds() >= renderer.delayMs()) {
                simulation.step();
                clock.restart();
            }

            const Game& g = simulation.game();
            renderer.setTitle(g.rule().name() + "  Gen " + std::to_string(g.generation()) +
                              "  Alive " + std::to_string(g.grid().aliveCount()) +
                              "  Max alive " + std::to_string(g.maxAlive()) + "  " +
                              std::to_string(renderer.delayMs()) + " ms" +
                              stateText(simulation, renderer.isPaused()) + "   " +
                              Renderer::controlsHelp());
            renderer.draw(g.grid());
        }
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
        return 1;
    }
}
