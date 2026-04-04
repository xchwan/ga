#pragma once
#include <memory>
#include <vector>

#include "ga_pkg/Chromosome.hpp"

class Unit
{
   public:
    virtual ~Unit() = default;

    virtual double fitness() const = 0;
    virtual std::shared_ptr<Chromosome> chromosome() const = 0;

    // Prototype pattern: create a new Unit of the same type with a new chromosome
    virtual std::shared_ptr<Unit> withChromosome(std::shared_ptr<Chromosome> chromosome) const = 0;

    // Factory: generate count randomly initialized Units to build the initial population
    virtual std::vector<std::shared_ptr<Unit>> generateUnits(int count) const = 0;
};
