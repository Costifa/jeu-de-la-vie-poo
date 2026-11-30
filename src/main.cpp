#include "Game.h"
#include <chrono>
#include <iostream>
#include <thread>

int main() {
    Game game(15, 15);

    // A glider
    game.grid().setAlive(0, 1, true);
    game.grid().setAlive(1, 2, true);
    game.grid().setAlive(2, 0, true);
    game.grid().setAlive(2, 1, true);
    game.grid().setAlive(2, 2, true);

    for (int i = 0; i < 100; i++) {
        std::cout << "\033[H\033[J";  // clear the screen
        std::cout << "Generation " << game.generation() << "\n";
        game.grid().print();
        std::cout << std::flush;

        std::this_thread::sleep_for(std::chrono::milliseconds(200));
        game.step();
    }
    return 0;
}