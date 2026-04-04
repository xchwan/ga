#pragma once
#include "ga_pkg/Unit.hpp"
#include "ga_pkg/strategies/crossover/CrossoverStrategy.hpp"
#include "ga_pkg/strategies/mutation/MutationStrategy.hpp"
#include "ga_pkg/strategies/selection/SelectionStrategy.hpp"
#include <memory>

class GAProblem {
public:
    int populationSize = 50;
    int generations    = 100;

    virtual ~GAProblem() = default;

    std::shared_ptr<Unit> run() const;

protected:
    virtual std::shared_ptr<Unit>              createPrototype()  const = 0;
    virtual std::shared_ptr<SelectionStrategy> createSelection()  const = 0;
    virtual std::shared_ptr<CrossoverStrategy> createCrossover()  const = 0;
    virtual std::shared_ptr<MutationStrategy>  createMutation()   const = 0;
};
