#include "Renderer.h"

Renderer::Renderer(int rows, int cols, int cellSize, int delayMs)
    : cellSize_(cellSize), delayMs_(delayMs), paused_(false),
      window_(sf::VideoMode({static_cast<unsigned>(cols * cellSize),
                             static_cast<unsigned>(rows * cellSize)}),
              "Conway's Game of Life") {
    window_.setFramerateLimit(60);
}

bool Renderer::isOpen() const { return window_.isOpen(); }
bool Renderer::isPaused() const { return paused_; }
int Renderer::delayMs() const { return delayMs_; }

void Renderer::setTitle(const std::string& title) { window_.setTitle(title); }

std::string Renderer::controlsHelp() {
    return "[Click] cell  [Space] pause  [R] random  [C] clear  [Up/Down] speed";
}

void Renderer::pollEvents(Grid& grid) {
    while (const std::optional event = window_.pollEvent()) {
        if (event->is<sf::Event::Closed>()) {
            window_.close();
        } else if (const auto* click = event->getIf<sf::Event::MouseButtonPressed>()) {
            if (click->button == sf::Mouse::Button::Left)
                handleClick(grid, click->position.x, click->position.y);
        } else if (const auto* key = event->getIf<sf::Event::KeyPressed>()) {
            handleKey(grid, key->code);
        }
    }
}

void Renderer::handleClick(Grid& grid, int x, int y) {
    // Convert the pixel position into a cell position.
    int r = y / cellSize_;
    int c = x / cellSize_;
    if (r >= 0 && r < grid.rows() && c >= 0 && c < grid.cols())
        grid.setAlive(r, c, !grid.isAlive(r, c));
}

void Renderer::handleKey(Grid& grid, sf::Keyboard::Key key) {
    if (key == sf::Keyboard::Key::Space) {
        paused_ = !paused_;
    } else if (key == sf::Keyboard::Key::R) {
        grid.randomize(0.3);
    } else if (key == sf::Keyboard::Key::C) {
        grid.clear();
    } else if (key == sf::Keyboard::Key::Up) {
        delayMs_ = delayMs_ / 2;  // faster
        if (delayMs_ < 10) delayMs_ = 10;
    } else if (key == sf::Keyboard::Key::Down) {
        delayMs_ = delayMs_ * 2;  // slower
        if (delayMs_ > 1000) delayMs_ = 1000;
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
