#include "Game.h"
#include "Menu.h"
#include "Renderer.h"
#include <chrono>
#include <string>
#include <thread>

int main() {
    Game game = Menu::createGame();
    int delayMs = Menu::chooseDelayMs();
    int maxGenerations = Menu::chooseMaxGenerations();

    // Smaller cells for big boards so the window fits on the screen.
    int cellSize = 25;
    while (cellSize > 5 && (game.grid().cols() * cellSize > 1200 ||
                            game.grid().rows() * cellSize > 750))
        cellSize--;
    Renderer renderer(game.grid().rows(), game.grid().cols(), cellSize);

    while (renderer.isOpen() && game.generation() < maxGenerations) {
        renderer.pollEvents();
        renderer.setTitle(game.rule().name() + "  Generation " +
                          std::to_string(game.generation()) + "  Alive: " +
                          std::to_string(game.grid().aliveCount()) + "  Max alive: " +
                          std::to_string(game.maxAlive()));
        renderer.draw(game.grid());

        std::this_thread::sleep_for(std::chrono::milliseconds(delayMs));
        game.step();
    }
    return 0;
}