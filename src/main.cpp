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

    for (int i = 0; i < 150; i++) {
        std::cout << "\033[H\033[J";
        std::cout << "Generation " << game.generation() << "\n";
        game.grid().print();
        std::cout << std::flush;

        std::this_thread::sleep_for(std::chrono::milliseconds(150));
        game.step();
    }
    return 0;
}