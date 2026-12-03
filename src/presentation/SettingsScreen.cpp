#include "presentation/SettingsScreen.h"
#include "metier/GameFactory.h"
#include <algorithm>
#include <stdexcept>

namespace {
const sf::Color kBackground(25, 28, 34);
const sf::Color kButton(55, 62, 75);
const sf::Color kSelected(60, 170, 90);
const sf::Color kDisabled(40, 43, 50);
const float kLeft = 40.f;    // x of the row names
const float kRight = 250.f;  // x of the buttons
const float kRowHeight = 52.f;

// The font is shipped with the project; the Windows / Linux system fonts are a fallback.
bool openFont(sf::Font& font) {
    const char* paths[] = {"assets/fonts/DejaVuSans.ttf", "C:/Windows/Fonts/arial.ttf",
                           "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf"};
    for (const char* p : paths)
        if (font.openFromFile(p)) return true;
    return false;
}
}  // namespace

SettingsScreen::SettingsScreen(const GuiSettings& initial)
    : s_(initial), window_(sf::VideoMode({760u, 640u}), "Game of Life - settings",
                           sf::Style::Titlebar | sf::Style::Close) {
    window_.setFramerateLimit(30);
    if (!openFont(font_))
        throw std::runtime_error("Cannot open the font assets/fonts/DejaVuSans.ttf");
}

std::optional<Game> SettingsScreen::run(GuiSettings& result) {
    while (window_.isOpen()) {
        while (const std::optional event = window_.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window_.close();
                return std::nullopt;
            } else if (const auto* m = event->getIf<sf::Event::MouseButtonPressed>()) {
                if (m->button == sf::Mouse::Button::Left)
                    click(static_cast<float>(m->position.x), static_cast<float>(m->position.y));
            } else if (const auto* t = event->getIf<sf::Event::TextEntered>()) {
                typeChar(t->unicode);
            } else if (const auto* k = event->getIf<sf::Event::KeyPressed>()) {
                if (k->code == sf::Keyboard::Key::Enter) startRequested_ = true;
                if (k->code == sf::Keyboard::Key::Escape) editingPath_ = false;
            }
        }
        if (startRequested_) {
            startRequested_ = false;
            std::optional<Game> game = tryStart();
            if (game) {
                result = s_;
                window_.close();
                return game;
            }
        }
        draw();
    }
    return std::nullopt;
}

// The business layer builds the game; a wrong file or size comes back as an exception.
std::optional<Game> SettingsScreen::tryStart() {
    try {
        return GameFactory::create(s_.game);
    } catch (const std::exception& e) {
        error_ = std::string("Error: ") + e.what();
        return std::nullopt;
    }
}

void SettingsScreen::click(float x, float y) {
    editingPath_ = false;
    for (const Button& b : buttons_)
        if (b.area.contains({x, y})) {
            b.action();
            return;
        }
}

void SettingsScreen::typeChar(char32_t c) {
    if (!editingPath_) return;
    std::string& path = s_.game.filePath;
    if (c == 8) {  // Backspace
        if (!path.empty()) path.pop_back();
    } else if (c >= 32 && c < 127) {
        path += static_cast<char>(c);
    }
    error_.clear();
}

void SettingsScreen::label(const std::string& text, float x, float y, unsigned size,
                           sf::Color color) {
    sf::Text t(font_, text, size);
    t.setFillColor(color);
    t.setPosition({x, y});
    window_.draw(t);
}

void SettingsScreen::button(const std::string& text, float x, float y, float w, bool selected,
                            bool enabled, std::function<void()> action) {
    sf::RectangleShape r({w, 36.f});
    r.setPosition({x, y});
    r.setFillColor(!enabled ? kDisabled : selected ? kSelected : kButton);
    r.setOutlineThickness(1.f);
    r.setOutlineColor(sf::Color(90, 98, 115));
    window_.draw(r);

    sf::Text t(font_, text, 16);
    t.setFillColor(enabled ? sf::Color::White : sf::Color(110, 110, 110));
    sf::FloatRect b = t.getLocalBounds();
    t.setPosition({x + (w - b.size.x) / 2.f - b.position.x, y + 8.f});
    window_.draw(t);

    if (enabled) buttons_.push_back({r.getGlobalBounds(), std::move(action)});
}

void SettingsScreen::numberRow(const std::string& name, float y, int& value, int min, int max,
                               int step, int bigStep, bool enabled) {
    label(name, kLeft, y + 6.f);
    int* v = &value;
    auto change = [v, min, max](int d) { *v = std::clamp(*v + d, min, max); };
    float x = kRight;
    if (bigStep > 0) {
        button("-" + std::to_string(bigStep), x, y, 60.f, false, enabled, [=] { change(-bigStep); });
        x += 66.f;
    }
    button("-" + std::to_string(step), x, y, 50.f, false, enabled, [=] { change(-step); });
    x += 56.f;
    label(enabled ? std::to_string(value) : "from the file", x + 10.f, y + 6.f, 18,
          enabled ? sf::Color::White : sf::Color(130, 130, 130));
    x += 130.f;
    button("+" + std::to_string(step), x, y, 50.f, false, enabled, [=] { change(step); });
    x += 56.f;
    if (bigStep > 0) button("+" + std::to_string(bigStep), x, y, 60.f, false, enabled, [=] { change(bigStep); });
}

void SettingsScreen::draw() {
    buttons_.clear();
    window_.clear(kBackground);
    GameSettings& g = s_.game;
    bool fileMode = g.mode == StartMode::File;

    label("Conway's Game of Life - choose the settings", kLeft, 18.f, 22, sf::Color::White);
    float y = 70.f;

    label("Rule", kLeft, y + 6.f);
    button("Classic B3/S23", kRight, y, 200.f, g.rule == RuleChoice::Classic, true,
           [&g] { g.rule = RuleChoice::Classic; });
    button("HighLife B36/S23", kRight + 210.f, y, 200.f, g.rule == RuleChoice::HighLife, true,
           [&g] { g.rule = RuleChoice::HighLife; });
    y += kRowHeight;

    label("Start mode", kLeft, y + 6.f);
    button("Random", kRight, y, 130.f, g.mode == StartMode::Random, true,
           [this] { s_.game.mode = StartMode::Random; error_.clear(); });
    button("Patterns", kRight + 140.f, y, 130.f, g.mode == StartMode::Patterns, true,
           [this] { s_.game.mode = StartMode::Patterns; error_.clear(); });
    button("File", kRight + 280.f, y, 130.f, fileMode, true,
           [this] { s_.game.mode = StartMode::File; editingPath_ = true; });
    y += kRowHeight;

    // File path box: click on it, then type (Backspace erases).
    label("Board file", kLeft, y + 6.f, 18, fileMode ? sf::Color(230, 230, 230) : sf::Color(110, 110, 110));
    sf::RectangleShape box({440.f, 36.f});
    box.setPosition({kRight, y});
    box.setFillColor(fileMode ? sf::Color(15, 15, 18) : kDisabled);
    box.setOutlineThickness(editingPath_ && fileMode ? 2.f : 1.f);
    box.setOutlineColor(editingPath_ && fileMode ? kSelected : sf::Color(90, 98, 115));
    window_.draw(box);
    std::string shown = g.filePath.empty() && !editingPath_ ? "click and type, e.g. boards/glider.txt"
                                                           : g.filePath + (editingPath_ ? "_" : "");
    label(shown, kRight + 8.f, y + 8.f, 16,
          g.filePath.empty() && !editingPath_ ? sf::Color(120, 120, 120) : sf::Color::White);
    if (fileMode) buttons_.push_back({box.getGlobalBounds(), [this] { editingPath_ = true; }});
    y += kRowHeight;

    numberRow("Rows", y, g.rows, 5, 50, 1, 5, !fileMode);
    y += kRowHeight;
    numberRow("Columns", y, g.cols, 5, 80, 1, 5, !fileMode);
    y += kRowHeight;

    label("Wrap around edges", kLeft, y + 6.f);
    button("No (walls)", kRight, y, 200.f, !g.wrap, true, [&g] { g.wrap = false; });
    button("Yes (torus)", kRight + 210.f, y, 200.f, g.wrap, true, [&g] { g.wrap = true; });
    y += kRowHeight;

    label("Speed", kLeft, y + 6.f);
    button("Slow 300 ms", kRight, y, 130.f, s_.delayMs == 300, true, [this] { s_.delayMs = 300; });
    button("Normal 100 ms", kRight + 140.f, y, 130.f, s_.delayMs == 100, true, [this] { s_.delayMs = 100; });
    button("Fast 30 ms", kRight + 280.f, y, 130.f, s_.delayMs == 30, true, [this] { s_.delayMs = 30; });
    y += kRowHeight;

    numberRow("Max generations", y, s_.maxGenerations, 10, 5000, 10, 100, true);
    y += kRowHeight + 10.f;

    button("PLAY  (Enter)", kRight, y, 260.f, true, true, [this] { startRequested_ = true; });
    y += 56.f;
    if (!error_.empty()) label(error_, kLeft, y, 16, sf::Color(240, 90, 80));

    window_.display();
}
