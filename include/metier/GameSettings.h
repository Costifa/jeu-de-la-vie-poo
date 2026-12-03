#pragma once
#include <string>

// Choices made by the player before the game starts.
// The presentation layer fills it (Menu or command line), the business layer uses it (GameFactory).
enum class RuleChoice { Classic, HighLife };
enum class StartMode { Random, Patterns, File };

struct GameSettings {
    RuleChoice rule = RuleChoice::Classic;
    StartMode mode = StartMode::Random;
    int rows = 20;           // not used in File mode: the size comes from the file
    int cols = 40;
    bool wrap = false;       // true: the edges are connected (torus)
    std::string filePath;    // only used in File mode
};
