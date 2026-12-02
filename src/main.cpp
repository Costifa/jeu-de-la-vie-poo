#include "Game.h"
#include "Menu.h"
#include <chrono>
#include <iostream>
#include <thread>

int main() {
    Game game(20, 40, Menu::chooseRule());
    int mode = Menu::chooseMode();
    Menu::setup(game, mode);

    const int maxGenerations = 500;
    while (game.generation() < maxGenerations) {
        std::cout << "\033[H\033[J";
        std::cout << game.rule().name() << "  Generation " << game.generation()
                  << "  Alive: " << game.grid().aliveCount() << "\n";
        game.grid().print();
        std::cout << std::flush;

        std::this_thread::sleep_for(std::chrono::milliseconds(100));

        Grid before = game.grid();
        game.step();

        if (game.grid().aliveCount() == 0) {
            std::cout << "Everything died at generation " << game.generation() << ".\n";
            break;
        }
        if (game.grid() == before) {
            std::cout << "Stable at generation " << game.generation() << ".\n";
            break;
        }
    }
    return 0;
}