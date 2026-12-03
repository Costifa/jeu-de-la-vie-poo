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

}  // namespace

int main(int argc, char* argv[]) {
    try {
        CommandLineOptions options = CommandLine::parse(argc, argv);
        GameSettings settings;
        Game game = buildGame(options, settings);
        int delayMs = Menu::chooseDelayMs();
        int maxGenerations = Menu::chooseMaxGenerations();

        // When a board file is loaded, each generation is saved in <file name>_out/.
        std::string folder;
        if (settings.mode == StartMode::File) folder = IterationFiles::folderFor(settings.filePath);
        Simulation simulation(std::move(game), maxGenerations, folder);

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
