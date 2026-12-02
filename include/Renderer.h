#pragma once
#include "Grid.h"
#include <SFML/Graphics.hpp>
#include <optional>
#include <string>

// Draws the grid in an SFML window and handles the player's mouse and keyboard.
//   Left click : toggle a cell        Space : pause / resume
//   R : random board   C : clear       Up / Down : faster / slower
class Renderer {
public:
    Renderer(int rows, int cols, int cellSize = 20, int delayMs = 100);

    bool isOpen() const;
    void pollEvents(Grid& grid);
    void draw(const Grid& grid);
    void setTitle(const std::string& title);

    bool isPaused() const;
    int delayMs() const;
    static std::string controlsHelp();

private:
    void handleClick(Grid& grid, int x, int y);
    void handleKey(Grid& grid, sf::Keyboard::Key key);

    int cellSize_;
    int delayMs_;
    bool paused_;
    sf::RenderWindow window_;
};
