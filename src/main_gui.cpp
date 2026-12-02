#include "Game.h"
#include "Menu.h"
#include "Renderer.h"
#include <exception>
#include <iostream>
#include <string>

// Usage:  game_gui.exe                         -> menu (rule, mode, size, wrap...)
//         game_gui.exe boards/glider.txt         -> board from the file, Classic rule
//         game_gui.exe boards/glider.txt --torus -> same, with the edges connected
int main(int argc, char* argv[]) {
    std::string argPath;
    bool torus = false;
    for (int i = 1; i < argc; i++) {
        std::string arg = argv[i];
        if (arg == "--torus") {
            torus = true;
        } else if (arg.rfind("--", 0) == 0) {
            std::cerr << "Error: unknown option " << arg << "\n";
            return 1;
        } else {
            argPath = arg;
        }
    }

    Game game(1, 1);  // temporary, replaced just below
    if (argPath.empty()) {
        game = Menu::createGame();
    } else {
        try {
            game = Menu::createGameFromFile(argPath, torus);
        } catch (const std::exception& e) {
            std::cerr << "Error: " << e.what() << "\n";
            return 1;
        }
    }
    int delayMs = Menu::chooseDelayMs();
    int maxGenerations = Menu::chooseMaxGenerations();

    // Smaller cells for big boards so the window fits on the screen.
    int cellSize = 25;
    while (cellSize > 5 && (game.grid().cols() * cellSize > 1200 ||
                            game.grid().rows() * cellSize > 750))
        cellSize--;
    Renderer renderer(game.grid().rows(), game.grid().cols(), cellSize, delayMs);
    std::cout << "Controls: " << Renderer::controlsHelp() << "\n";

    sf::Clock clock;      // time since the last generation
    bool stable = false;  // true when a step did not change the grid
    while (renderer.isOpen()) {
        // If the player changes the grid, the automaton can evolve again.
        if (renderer.pollEvents(game.grid())) stable = false;

        bool limitReached = game.generation() >= maxGenerations;
        if (!renderer.isPaused() && !limitReached && !stable &&
            clock.getElapsedTime().asMilliseconds() >= renderer.delayMs()) {
            Grid before = game.grid();
            game.step();
            stable = (game.grid() == before);  // the automaton does not evolve any more
            clock.restart();
        }

        std::string state = "";
        if (limitReached) state = "  [LIMIT REACHED]";
        else if (stable) state = "  [STABLE]";
        else if (renderer.isPaused()) state = "  [PAUSED]";

        renderer.setTitle(game.rule().name() + "  Gen " + std::to_string(game.generation()) +
                          "  Alive " + std::to_string(game.grid().aliveCount()) +
                          "  Max alive " + std::to_string(game.maxAlive()) + "  " +
                          std::to_string(renderer.delayMs()) + " ms" + state + "   " +
                          Renderer::controlsHelp());
        renderer.draw(game.grid());
    }
    return 0;
}