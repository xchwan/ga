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

    // Prototype pattern: 用新的 chromosome 建立同型別的新 Unit
    virtual std::shared_ptr<Unit> withChromosome(std::shared_ptr<Chromosome> chromosome) const = 0;

    // Factory: 產生 count 個隨機初始 Unit，用來建立初始種群
    virtual std::vector<std::shared_ptr<Unit>> generateUnits(int count) const = 0;
};
