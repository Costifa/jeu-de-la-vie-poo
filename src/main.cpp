#include "Game.h"
#include <iostream>

int main() {
    Game game(5, 5);
    game.grid().setAlive(2, 1, true);
    game.grid().setAlive(2, 2, true);
    game.grid().setAlive(2, 3, true);

    for (int i = 0; i < 3; i++) {
        std::cout << "Generation " << game.generation() << ":\n";
        game.grid().print();
        std::cout << '\n';
        game.step();
    }
    return 0;
}