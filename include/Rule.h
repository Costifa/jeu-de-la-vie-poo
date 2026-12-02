#pragma once
#include <string>

class Rule {
public:
    virtual ~Rule() = default;
    virtual bool nextState(bool alive, int neighbors) const = 0;
    virtual std::string name() const = 0;
};

class ClassicRule : public Rule {
public:
    bool nextState(bool alive, int neighbors) const override;
    std::string name() const override;
};

class HighLifeRule : public Rule {
public:
    bool nextState(bool alive, int neighbors) const override;
    std::string name() const override;
};