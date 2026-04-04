#pragma once
#include <memory>
#include <vector>

class Unit {
public:
    virtual ~Unit() = default;

    virtual double fitness() const = 0;
    virtual std::vector<bool> chromosome() const = 0;

    // Prototype pattern: create a new instance with the given chromosome
    virtual std::shared_ptr<Unit> withChromosome(std::vector<bool> genes) const = 0;

    // Factory: generate 'count' random units of this type for the initial population
    virtual std::vector<std::shared_ptr<Unit>> generateUnits(int count) const = 0;
};
