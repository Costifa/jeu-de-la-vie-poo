#include "metier/Rule.h"

bool ClassicRule::nextState(bool alive, int neighbors) const {
    if (alive) return neighbors == 2 || neighbors == 3;
    return neighbors == 3;
}
std::string ClassicRule::name() const { return "Classic (B3/S23)"; }
std::unique_ptr<Rule> ClassicRule::clone() const { return std::make_unique<ClassicRule>(); }

bool HighLifeRule::nextState(bool alive, int neighbors) const {
    if (alive) return neighbors == 2 || neighbors == 3;
    return neighbors == 3 || neighbors == 6;
}
std::string HighLifeRule::name() const { return "HighLife (B36/S23)"; }
std::unique_ptr<Rule> HighLifeRule::clone() const { return std::make_unique<HighLifeRule>(); }