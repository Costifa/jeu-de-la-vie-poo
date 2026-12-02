#include "Menu.h"
#include "BoardFile.h"
#include "Pattern.h"
#include <iostream>
#include <string>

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
    while (mode < 1 || mode > 3) {
        std::cout << "Choose a mode:\n";
        std::cout << "  1 - Random board\n";
        std::cout << "  2 - Patterns (glider, spaceship, blinker, block)\n";
        std::cout << "  3 - Load a board from a file\n";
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

Game Menu::createGame() {
    std::unique_ptr<Rule> rule = chooseRule();
    int mode = chooseMode();

    if (mode == 3) {
        while (true) {
            std::cout << "File path (for example boards/glider.txt): ";
            std::string path;
            std::cin >> path;
            try {
                BoardData data = BoardFile::read(path);
                Game game(data.rows, data.cols, std::move(rule));
                BoardFile::apply(data, game.grid());
                return game;
            } catch (const std::exception& e) {
                std::cout << "Error: " << e.what() << "\n";
            }
        }
    }

    Game game(20, 40, std::move(rule));
    setup(game, mode);
    return game;
}