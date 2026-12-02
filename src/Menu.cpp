#include "Menu.h"
#include "Pattern.h"
#include <iostream>

std::unique_ptr<Rule> Menu::chooseRule() {
    int choice = 0;
    while (choice != 1 && choice != 2) {
        std::cout << "Choose a rule set:\n";
        std::cout << "  1 - Classic Conway (B3/S23)\n";
        std::cout << "  2 - HighLife (B36/S23)\n";
        std::cout << "Your choice: ";
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(1000, '\n');
            choice = 0;
        }
    }
    if (choice == 1) return std::make_unique<ClassicRule>();
    return std::make_unique<HighLifeRule>();
}

int Menu::chooseMode() {
    int mode = 0;
    while (mode != 1 && mode != 2) {
        std::cout << "Choose a mode:\n";
        std::cout << "  1 - Random board\n";
        std::cout << "  2 - Patterns (glider, spaceship, blinker, block)\n";
        std::cout << "Your choice: ";
        if (!(std::cin >> mode)) {
            std::cin.clear();
            std::cin.ignore(1000, '\n');
            mode = 0;
        }
    }
    return mode;
}

void Menu::setup(Game& game, int mode) {
    if (mode == 1) {
        game.grid().randomize(0.3);
    } else {
        Pattern::glider().placeOn(game.grid(), 1, 1);
        Pattern::lwss().placeOn(game.grid(), 10, 5);
        Pattern::blinker().placeOn(game.grid(), 15, 25);
        Pattern::block().placeOn(game.grid(), 3, 30);
    }
}