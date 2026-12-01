#include "Renderer.h"

Renderer::Renderer(int rows, int cols, int cellSize)
    : cellSize_(cellSize),
      window_(sf::VideoMode({static_cast<unsigned>(cols * cellSize),
                             static_cast<unsigned>(rows * cellSize)}),
              "Conway's Game of Life") {
    window_.setFramerateLimit(60);
}

bool Renderer::isOpen() const { return window_.isOpen(); }

void Renderer::setTitle(const std::string& title) { window_.setTitle(title); }

void Renderer::pollEvents() {
    while (const std::optional event = window_.pollEvent()) {
        if (event->is<sf::Event::Closed>()) window_.close();
    }
}

void Renderer::draw(const Grid& grid) {
    window_.clear(sf::Color(20, 20, 20));

    sf::RectangleShape cell(sf::Vector2f(cellSize_ - 1.f, cellSize_ - 1.f));
    cell.setFillColor(sf::Color(60, 220, 90));

    for (int r = 0; r < grid.rows(); r++) {
        for (int c = 0; c < grid.cols(); c++) {
            if (grid.isAlive(r, c)) {
                cell.setPosition(sf::Vector2f(static_cast<float>(c * cellSize_),
                                              static_cast<float>(r * cellSize_)));
                window_.draw(cell);
            }
        }
    }
    window_.display();
}