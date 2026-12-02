#pragma once
#include <memory>
#include <string>

class Rule {
public:
    virtual ~Rule() = default;
    virtual bool nextState(bool alive, int neighbors) const = 0;
    virtual std::string name() const = 0;
    // Returns a new copy of this rule (used when a Game needs its own rule object).
    virtual std::unique_ptr<Rule> clone() const = 0;
};

class ClassicRule : public Rule {
public:
    bool nextState(bool alive, int neighbors) const override;
    std::string name() const override;
    std::unique_ptr<Rule> clone() const override;
};

class HighLifeRule : public Rule {
public:
    bool nextState(bool alive, int neighbors) const override;
    std::string name() const override;
    std::unique_ptr<Rule> clone() const override;
};