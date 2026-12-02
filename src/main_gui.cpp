#include "Game.h"
#include "Menu.h"
#include "Renderer.h"
#include <chrono>
#include <string>
#include <thread>

int main() {
    Game game(20, 40, Menu::chooseRule());
    int mode = Menu::chooseMode();
    Menu::setup(game, mode);

    Renderer renderer(game.grid().rows(), game.grid().cols(), 25);

    const int maxGenerations = 1000;
    while (renderer.isOpen() && game.generation() < maxGenerations) {
        renderer.pollEvents();
        renderer.setTitle(game.rule().name() + "  Generation " +
                          std::to_string(game.generation()) + "  Alive: " +
                          std::to_string(game.grid().aliveCount()));
        renderer.draw(game.grid());

        std::this_thread::sleep_for(std::chrono::milliseconds(100));
        game.step();
    }
    return 0;
}