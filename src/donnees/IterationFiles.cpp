#include "donnees/IterationFiles.h"
#include <filesystem>
#include <stdexcept>

IterationFiles::IterationFiles(const std::string& folder) : folder_(folder) {
    try {
        std::filesystem::create_directories(folder_);
        // Remove the files of a previous run, so the folder only shows this run.
        for (const auto& entry : std::filesystem::directory_iterator(folder_)) {
            std::string name = entry.path().filename().string();
            if (name.rfind("iteration_", 0) == 0) std::filesystem::remove(entry.path());
        }
    } catch (const std::filesystem::filesystem_error& e) {
        throw std::runtime_error("Cannot prepare the folder " + folder_ + ": " + e.what());
    }
}

std::string IterationFiles::folderFor(const std::string& inputPath) {
    return std::filesystem::path(inputPath).stem().string() + "_out";
}

void IterationFiles::write(int generation, const BoardData& data) const {
    BoardFile::write(data, folder_ + "/iteration_" + std::to_string(generation) + ".txt");
}

const std::string& IterationFiles::folder() const { return folder_; }
