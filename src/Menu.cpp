#include "Menu.h"
#include "BoardFile.h"
#include "Pattern.h"
#include <cstdlib>
#include <iostream>
#include <string>

std::unique_ptr<Rule> Menu::chooseRule() {
    std::cout << "Choose a rule set:\n";
    std::cout << "  1 - Classic Conway (B3/S23)\n";
    std::cout << "  2 - HighLife (B36/S23)\n";
    int choice = askNumber("Your choice", 1, 2);
    if (choice == 1) return std::make_unique<ClassicRule>();
    return std::make_unique<HighLifeRule>();
}

int Menu::chooseMode() {
    std::cout << "Choose a mode:\n";
    std::cout << "  1 - Random board\n";
    std::cout << "  2 - Patterns (glider, spaceship, blinker, block, toad, beacon, pulsar)\n";
    std::cout << "  3 - Load a board from a file\n";
    return askNumber("Your choice", 1, 3);
}

int Menu::askNumber(const std::string& question, int min, int max) {
    int value = min - 1;
    while (value < min || value > max) {
        std::cout << question << " (" << min << "-" << max << "): ";
        if (!(std::cin >> value)) {
            if (std::cin.eof()) {  // input closed (Ctrl+D / Ctrl+Z): stop cleanly
                std::cout << "\nNo more input, bye.\n";
                std::exit(0);
            }
            std::cin.clear();
            std::cin.ignore(1000, '\n');
            value = min - 1;
        }
    }
    return value;
}

void Menu::chooseSize(int& rows, int& cols) {
    rows = askNumber("Number of rows", 5, 50);
    cols = askNumber("Number of columns", 5, 80);
}

int Menu::chooseDelayMs() {
    std::cout << "Choose a speed:\n";
    std::cout << "  1 - Slow (300 ms)\n";
    std::cout << "  2 - Normal (100 ms)\n";
    std::cout << "  3 - Fast (30 ms)\n";
    int speed = askNumber("Your choice", 1, 3);
    if (speed == 1) return 300;
    if (speed == 2) return 100;
    return 30;
}

bool Menu::chooseWrap() {
    std::cout << "Wrap around the edges? (y/n): ";
    while (true) {
        std::string answer;
        if (!(std::cin >> answer)) {  // input closed (Ctrl+D / Ctrl+Z): stop cleanly
            std::cout << "\nNo more input, bye.\n";
            std::exit(0);
        }
        if (answer == "y" || answer == "Y") return true;
        if (answer == "n" || answer == "N") return false;
        std::cout << "Please type y or n: ";
    }
}

int Menu::chooseMaxGenerations() {
    return askNumber("Maximum number of generations", 10, 5000);
}

void Menu::setup(Game& game, int mode) {
    if (mode == 1) {
        game.grid().randomize(0.3);
        return;
    }

    // Positions depend on the board size so the patterns fit on any board.
    int rows = game.grid().rows();
    int cols = game.grid().cols();
    Pattern::glider().placeOn(game.grid(), 1, 1);
    Pattern::blinker().placeOn(game.grid(), rows - 3, cols / 2 - 1);
    if (rows >= 15 && cols >= 20) {
        Pattern::lwss().placeOn(game.grid(), rows / 2, 2);
        Pattern::block().placeOn(game.grid(), 2, cols - 5);
    }

    // The pulsar is 13 x 13, so these patterns need a bigger board (20 x 40 or more).
    if (rows >= 20 && cols >= 40) {
        Pattern::pulsar().placeOn(game.grid(), 2, cols / 2 - 6);
        Pattern::toad().placeOn(game.grid(), rows / 2 - 3, cols - 10);
        Pattern::beacon().placeOn(game.grid(), rows - 6, cols - 10);
    }
}

Game Menu::createGameFromFile(const std::string& path, bool wrap) {
    BoardData data = BoardFile::read(path);  // throws if the file is wrong
    Game game(data.rows, data.cols, std::make_unique<ClassicRule>());
    game.grid().setWrap(wrap);
    BoardFile::apply(data, game.grid());
    return game;
}

Game Menu::createGame() {
    std::string filePath;
    return createGame(filePath);
}

Game Menu::createGame(std::string& filePath) {
    filePath = "";
    std::unique_ptr<Rule> rule = chooseRule();
    int mode = chooseMode();

    if (mode == 3) {
        while (true) {
            std::cout << "File path (for example boards/glider.txt): ";
            std::string path;
            if (!(std::cin >> path)) std::exit(0);  // input closed
            try {
                BoardData data = BoardFile::read(path);
                Game game(data.rows, data.cols, std::move(rule));
                game.grid().setWrap(chooseWrap());
                BoardFile::apply(data, game.grid());
                filePath = path;
                return game;
            } catch (const std::exception& e) {
                std::cout << "Error: " << e.what() << "\n";
            }
        }
    }

    int rows = 20;
    int cols = 40;
    chooseSize(rows, cols);
    Game game(rows, cols, std::move(rule));
    game.grid().setWrap(chooseWrap());
    setup(game, mode);
    return game;
}
