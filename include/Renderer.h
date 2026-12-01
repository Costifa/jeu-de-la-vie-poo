#pragma once
#include "Grid.h"
#include <SFML/Graphics.hpp>
#include <optional>
#include <string>

class Renderer {
public:
    Renderer(int rows, int cols, int cellSize = 20);

    bool isOpen() const;
    void pollEvents();
    void draw(const Grid& grid);
    void setTitle(const std::string& title);

private:
    int cellSize_;
    sf::RenderWindow window_;
};