#pragma once
#include <memory>

#include "ga_pkg/Unit.hpp"
#include "ga_pkg/strategies/crossover/CrossoverStrategy.hpp"
#include "ga_pkg/strategies/mutation/MutationStrategy.hpp"
#include "ga_pkg/strategies/selection/SelectionStrategy.hpp"

// Pure abstract problem definition: describes only "what the problem is", with no dependency on GAfacade
// GAfacade depends on Problem and calls its factory methods to complete assembly and execution
class Problem
{
   public:
    int populationSize = 50;
    int generations = 100;

    virtual ~Problem() = default;

    // Strategy factories (called by GAfacade)
    virtual std::shared_ptr<Unit> createPrototype() const = 0;
    virtual std::shared_ptr<SelectionStrategy> createSelection() const = 0;
    virtual std::shared_ptr<CrossoverStrategy> createCrossover() const = 0;
    virtual std::shared_ptr<MutationStrategy> createMutation() const = 0;

    // Problem description and result output (called by GAfacade::runAndPrint)
    virtual void describe() const = 0;
    virtual void printResult(const Unit& best) const = 0;
};
