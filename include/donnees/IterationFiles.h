#pragma once
#include "donnees/BoardFile.h"
#include <string>

// Data layer: the output folder of a run, "<name of the input file>_out/".
// Each generation is saved as iteration_N.txt, in the same format as the input file.
class IterationFiles {
public:
    // Creates the folder and removes the iteration_*.txt files of an older run.
    // Throws std::runtime_error if the folder cannot be created.
    explicit IterationFiles(const std::string& folder);

    // "boards/glider.txt" -> "glider_out"
    static std::string folderFor(const std::string& inputPath);

    void write(int generation, const BoardData& data) const;
    const std::string& folder() const;

private:
    std::string folder_;
};
