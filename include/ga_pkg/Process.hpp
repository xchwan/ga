#pragma once
#include <memory>
#include <random>
#include <vector>

#include "ga_pkg/Unit.hpp"
#include "ga_pkg/strategies/crossover/CrossoverStrategy.hpp"
#include "ga_pkg/strategies/mutation/MutationStrategy.hpp"
#include "ga_pkg/strategies/selection/SelectionStrategy.hpp"

class Process
{
   public:
    Process(std::shared_ptr<SelectionStrategy> selection,
            std::shared_ptr<CrossoverStrategy> crossover,
            std::shared_ptr<MutationStrategy> mutation);

    std::vector<std::shared_ptr<Unit>> selection(
        const std::vector<std::shared_ptr<Unit>>& population) const;

    std::vector<std::shared_ptr<Unit>> crossover(
        const std::vector<std::shared_ptr<Unit>>& parents) const;

    std::vector<std::shared_ptr<Unit>> mutation(
        const std::vector<std::shared_ptr<Unit>>& population) const;

   private:
    std::shared_ptr<SelectionStrategy> selection_;
    std::shared_ptr<CrossoverStrategy> crossover_;
    std::shared_ptr<MutationStrategy> mutation_;
    mutable std::mt19937 rng_;
};
