#include "BoardFile.h"
#include "Game.h"
#include "Menu.h"
#include <chrono>
#include <exception>
#include <filesystem>
#include <iostream>
#include <string>
#include <thread>

// Usage:  game.exe                         -> menu (rule, mode, size, wrap...)
//         game.exe boards/glider.txt         -> board from the file, Classic rule
//         game.exe boards/glider.txt --torus -> same, with the edges connected
int main(int argc, char* argv[]) {
    std::string argPath;
    bool torus = false;
    for (int i = 1; i < argc; i++) {
        std::string arg = argv[i];
        if (arg == "--torus") {
            torus = true;
        } else if (arg.rfind("--", 0) == 0) {
            std::cerr << "Error: unknown option " << arg << "\n";
            return 1;
        } else {
            argPath = arg;
        }
    }

    std::string filePath;  // the board file that was loaded (empty for random / patterns)
    Game game(1, 1);  // temporary, replaced just below
    if (argPath.empty()) {
        game = Menu::createGame(filePath);
    } else {
        try {
            game = Menu::createGameFromFile(argPath, torus);
            filePath = argPath;
        } catch (const std::exception& e) {
            std::cerr << "Error: " << e.what() << "\n";
            return 1;
        }
    }
    int delayMs = Menu::chooseDelayMs();
    int maxGenerations = Menu::chooseMaxGenerations();

    // Each iteration is also saved in <file name>_out/iteration_N.txt (same format as the input).
    std::string outDir;
    if (!filePath.empty()) {
        outDir = std::filesystem::path(filePath).stem().string() + "_out";
        try {
            std::filesystem::create_directories(outDir);
            // Remove the iteration files of a previous run, so the folder only shows this run.
            for (const auto& entry : std::filesystem::directory_iterator(outDir)) {
                std::string name = entry.path().filename().string();
                if (name.rfind("iteration_", 0) == 0) std::filesystem::remove(entry.path());
            }
            BoardFile::write(game.grid(), outDir + "/iteration_0.txt");
        } catch (const std::exception& e) {
            std::cerr << "Error: " << e.what() << "\n";
            return 1;
        }
    }

    while (game.generation() < maxGenerations) {
        std::cout << "\033[H\033[J";
        std::cout << game.rule().name() << "  Generation " << game.generation()
                  << "  Alive: " << game.grid().aliveCount()
                  << "  Max alive: " << game.maxAlive() << "\n";
        game.grid().print();
        std::cout << std::flush;

        std::this_thread::sleep_for(std::chrono::milliseconds(delayMs));

        Grid before = game.grid();
        game.step();
        if (!outDir.empty())
            BoardFile::write(game.grid(),
                             outDir + "/iteration_" + std::to_string(game.generation()) + ".txt");

        if (game.grid().aliveCount() == 0) {
            std::cout << "Everything died at generation " << game.generation() << ".\n";
            break;
        }
        if (game.grid() == before) {
            std::cout << "Stable at generation " << game.generation() << ".\n";
            break;
        }
    }
    std::cout << "Maximum alive cells: " << game.maxAlive() << "\n";
    if (!outDir.empty())
        std::cout << "Iterations saved in " << outDir << "/\n";
    return 0;
}
