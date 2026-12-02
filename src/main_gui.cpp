#include "Game.h"
#include "Menu.h"
#include "Renderer.h"
#include <iostream>
#include <string>

int main() {
    Game game = Menu::createGame();
    int delayMs = Menu::chooseDelayMs();
    int maxGenerations = Menu::chooseMaxGenerations();

    // Smaller cells for big boards so the window fits on the screen.
    int cellSize = 25;
    while (cellSize > 5 && (game.grid().cols() * cellSize > 1200 ||
                            game.grid().rows() * cellSize > 750))
        cellSize--;
    Renderer renderer(game.grid().rows(), game.grid().cols(), cellSize, delayMs);
    std::cout << "Controls: " << Renderer::controlsHelp() << "\n";

    sf::Clock clock;  // time since the last generation
    while (renderer.isOpen()) {
        renderer.pollEvents(game.grid());

        bool limitReached = game.generation() >= maxGenerations;
        if (!renderer.isPaused() && !limitReached &&
            clock.getElapsedTime().asMilliseconds() >= renderer.delayMs()) {
            game.step();
            clock.restart();
        }

        std::string state = "";
        if (limitReached) state = "  [LIMIT REACHED]";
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