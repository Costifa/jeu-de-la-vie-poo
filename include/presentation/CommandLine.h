#pragma once
#include <string>

// Presentation layer: reads the program arguments.
//   game.exe                          -> no file: the menu asks everything
//   game.exe boards/glider.txt        -> board from the file, Classic rule
//   game.exe boards/glider.txt --torus -> same, with the edges connected
struct CommandLineOptions {
    std::string filePath;  // empty if no file was given
    bool torus = false;
};

class CommandLine {
public:
    // Throws std::invalid_argument for an unknown option or a second file.
    static CommandLineOptions parse(int argc, const char* const argv[]);
};
