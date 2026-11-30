#include "Game.h"
#include "Pattern.h"
#include <chrono>
#include <iostream>
#include <thread>

int main() {
    Game game(20, 40);

    Pattern::glider().placeOn(game.grid(), 1, 1);
    Pattern::lwss().placeOn(game.grid(), 10, 5);
    Pattern::blinker().placeOn(game.grid(), 15, 25);
    Pattern::block().placeOn(game.grid(), 3, 30);

    const int maxGenerations = 500;
    while (game.generation() < maxGenerations) {
        std::cout << "\033[H\033[J";
        std::cout << "Generation " << game.generation()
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