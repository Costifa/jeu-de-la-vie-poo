#include "donnees/IterationFiles.h"
#include "metier/GameFactory.h"
#include "metier/Simulation.h"
#include "presentation/CommandLine.h"
#include "presentation/ConsoleView.h"
#include "presentation/Menu.h"
#include <chrono>
#include <exception>
#include <iostream>
#include <string>
#include <thread>

// Console version. main() only connects the layers:
//   presentation (CommandLine, Menu, ConsoleView) -> business (GameFactory, Simulation)
//   -> data (BoardFile, IterationFiles, used by the business layer).
//
// Usage:  game.exe                          -> menu (rule, mode, size, wrap...)
//         game.exe boards/glider.txt         -> board from the file, Classic rule
//         game.exe boards/glider.txt --torus -> same, with the edges connected
namespace {

// Builds the game from the command line, or with the menu when no file is given.
Game buildGame(const CommandLineOptions& options, GameSettings& settings) {
    if (options.filePath.empty()) return Menu::createGame(settings);
    settings.mode = StartMode::File;
    settings.rule = RuleChoice::Classic;
    settings.filePath = options.filePath;
    settings.wrap = options.torus;
    return GameFactory::create(settings);  // throws if the file is wrong
}

// The console version saves every run: boards/glider.txt -> glider_out/,
// a random board -> random_out/, the patterns -> patterns_out/.
std::string outputFolder(const GameSettings& settings) {
    switch (settings.mode) {
        case StartMode::File:     return IterationFiles::folderFor(settings.filePath);
        case StartMode::Random:   return "random_out";
        case StartMode::Patterns: return "patterns_out";
    }
    return "game_out";
}

}  // namespace

int main(int argc, char* argv[]) {
    try {
        CommandLineOptions options = CommandLine::parse(argc, argv);
        GameSettings settings;
        Game game = buildGame(options, settings);
        int delayMs = Menu::chooseDelayMs();
        int maxGenerations = Menu::chooseMaxGenerations();

        // Each generation is saved in a folder (iteration_0.txt, iteration_1.txt, ...).
        Simulation simulation(std::move(game), maxGenerations, outputFolder(settings));

        ConsoleView::show(simulation);
        while (simulation.isRunning()) {
            std::this_thread::sleep_for(std::chrono::milliseconds(delayMs));
            simulation.step();
            ConsoleView::show(simulation);  // the last generation is shown too
        }
        ConsoleView::printEnd(simulation);
        return 0;
    } catch (const InputClosed&) {
        std::cout << "\nNo more input, bye.\n";
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
        return 1;
    }
}
