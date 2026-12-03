#include "presentation/Menu.h"
#include "metier/GameFactory.h"
#include <iostream>

RuleChoice Menu::chooseRule() {
    std::cout << "Choose a rule set:\n";
    std::cout << "  1 - Classic Conway (B3/S23)\n";
    std::cout << "  2 - HighLife (B36/S23)\n";
    int choice = askNumber("Your choice", 1, 2);
    return choice == 1 ? RuleChoice::Classic : RuleChoice::HighLife;
}

StartMode Menu::chooseMode() {
    std::cout << "Choose a mode:\n";
    std::cout << "  1 - Random board\n";
    std::cout << "  2 - Patterns (glider, spaceship, blinker, block, toad, beacon, pulsar)\n";
    std::cout << "  3 - Load a board from a file\n";
    int choice = askNumber("Your choice", 1, 3);
    if (choice == 1) return StartMode::Random;
    if (choice == 2) return StartMode::Patterns;
    return StartMode::File;
}

int Menu::askNumber(const std::string& question, int min, int max) {
    int value = min - 1;
    while (value < min || value > max) {
        std::cout << question << " (" << min << "-" << max << "): ";
        if (!(std::cin >> value)) {
            if (std::cin.eof()) throw InputClosed();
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
        if (!(std::cin >> answer)) throw InputClosed();
        if (answer == "y" || answer == "Y") return true;
        if (answer == "n" || answer == "N") return false;
        std::cout << "Please type y or n: ";
    }
}

std::string Menu::chooseFilePath() {
    std::cout << "File path (for example boards/glider.txt): ";
    std::string path;
    if (!(std::cin >> path)) throw InputClosed();
    return path;
}

int Menu::chooseMaxGenerations() {
    return askNumber("Maximum number of generations", 10, 5000);
}

Game Menu::createGame(GameSettings& settings) {
    settings = GameSettings();
    settings.rule = chooseRule();
    settings.mode = chooseMode();

    if (settings.mode != StartMode::File) {
        chooseSize(settings.rows, settings.cols);
        settings.wrap = chooseWrap();
        return GameFactory::create(settings);
    }

    while (true) {
        settings.filePath = chooseFilePath();
        try {
            Game game = GameFactory::create(settings);  // reads the file (data layer)
            settings.wrap = chooseWrap();                // asked only when the file is correct
            game.grid().setWrap(settings.wrap);
            return game;
        } catch (const std::runtime_error& e) {
            std::cout << "Error: " << e.what() << "\n";
        }
    }
}
