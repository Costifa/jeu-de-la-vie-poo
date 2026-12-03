#include "presentation/Renderer.h"
#include "metier/Pattern.h"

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
    return "[Click] cell  [Right click] obstacle  [1-5] pattern  [Space] pause  [R] random  "
           "[C] clear  [Up/Down] speed";
}

bool Renderer::pollEvents(Grid& grid) {
    bool changed = false;
    while (const std::optional event = window_.pollEvent()) {
        if (event->is<sf::Event::Closed>()) {
            window_.close();
        } else if (const auto* click = event->getIf<sf::Event::MouseButtonPressed>()) {
            if (handleClick(grid, click->button, click->position.x, click->position.y))
                changed = true;
        } else if (const auto* key = event->getIf<sf::Event::KeyPressed>()) {
            if (handleKey(grid, key->code)) changed = true;
        }
    }
    return changed;
}

bool Renderer::handleClick(Grid& grid, sf::Mouse::Button button, int x, int y) {
    // Convert the pixel position into a cell position.
    int r = y / cellSize_;
    int c = x / cellSize_;
    if (r < 0 || r >= grid.rows() || c < 0 || c >= grid.cols()) return false;

    if (button == sf::Mouse::Button::Left) {
        if (grid.isObstacle(r, c)) return false;
        grid.setAlive(r, c, !grid.isAlive(r, c));  // does nothing on an obstacle
        return true;
    }
    if (button == sf::Mouse::Button::Right) {
        if (grid.isObstacle(r, c))
            grid.removeObstacle(r, c);
        else
            grid.setObstacle(r, c, grid.isAlive(r, c));  // keeps alive / dead
        return true;
    }
    return false;
}

bool Renderer::handleKey(Grid& grid, sf::Keyboard::Key key) {
    if (key == sf::Keyboard::Key::Space) {
        paused_ = !paused_;
    } else if (key == sf::Keyboard::Key::R) {
        grid.randomize(0.3);
        return true;
    } else if (key == sf::Keyboard::Key::C) {
        grid.clear();
        return true;
    } else if (key == sf::Keyboard::Key::Up) {
        delayMs_ = delayMs_ / 2;  // faster
        if (delayMs_ < 10) delayMs_ = 10;
    } else if (key == sf::Keyboard::Key::Down) {
        delayMs_ = delayMs_ * 2;  // slower
        if (delayMs_ > 1000) delayMs_ = 1000;
    } else if (key >= sf::Keyboard::Key::Num1 && key <= sf::Keyboard::Key::Num5) {
        int number = static_cast<int>(key) - static_cast<int>(sf::Keyboard::Key::Num1) + 1;
        return placePattern(grid, number);
    }
    return false;
}

// Places a pattern with its top-left corner under the mouse.
bool Renderer::placePattern(Grid& grid, int number) {
    sf::Vector2i mouse = sf::Mouse::getPosition(window_);
    int r = mouse.y / cellSize_;
    int c = mouse.x / cellSize_;
    if (r < 0 || r >= grid.rows() || c < 0 || c >= grid.cols()) return false;

    Pattern pattern = Pattern::glider();
    if (number == 2) pattern = Pattern::blinker();
    if (number == 3) pattern = Pattern::block();
    if (number == 4) pattern = Pattern::lwss();
    if (number == 5) pattern = Pattern::pulsar();
    pattern.placeOn(grid, r, c);
    return true;
}

void Renderer::draw(const Grid& grid) {
    window_.clear(sf::Color(20, 20, 20));

    sf::RectangleShape cell(sf::Vector2f(cellSize_ - 1.f, cellSize_ - 1.f));

    for (int r = 0; r < grid.rows(); r++) {
        for (int c = 0; c < grid.cols(); c++) {
            // green: alive, orange: alive obstacle, dark red: dead obstacle, nothing: dead
            if (grid.isObstacle(r, c))
                cell.setFillColor(grid.isAlive(r, c) ? sf::Color(240, 160, 40)
                                                     : sf::Color(120, 40, 40));
            else if (grid.isAlive(r, c))
                cell.setFillColor(sf::Color(60, 220, 90));
            else
                continue;
            cell.setPosition(sf::Vector2f(static_cast<float>(c * cellSize_),
                                          static_cast<float>(r * cellSize_)));
            window_.draw(cell);
        }
    }
    window_.display();
}
