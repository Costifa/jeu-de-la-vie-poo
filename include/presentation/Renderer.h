#pragma once
#include "metier/Grid.h"
#include <SFML/Graphics.hpp>
#include <optional>
#include <string>

// Draws the grid in an SFML window and handles the player's mouse and keyboard.
//   Left click : toggle a cell        Right click : toggle an obstacle
//   Space : pause / resume   R : random board   C : clear   Up / Down : faster / slower
//   1-5 : place a pattern at the mouse (glider, blinker, block, LWSS, pulsar)
class Renderer {
public:
    Renderer(int rows, int cols, int cellSize = 20, int delayMs = 100);

    bool isOpen() const;
    // Handles the window events. Returns true if the player changed the grid.
    bool pollEvents(Grid& grid);
    void draw(const Grid& grid);
    void setTitle(const std::string& title);

    bool isPaused() const;
    int delayMs() const;
    static std::string controlsHelp();

private:
    bool handleClick(Grid& grid, sf::Mouse::Button button, int x, int y);
    bool handleKey(Grid& grid, sf::Keyboard::Key key);
    bool placePattern(Grid& grid, int number);

    int cellSize_;
    int delayMs_;
    bool paused_;
    sf::RenderWindow window_;
};
