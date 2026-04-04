#pragma once
#include "strategies/crossover/CrossoverStrategy.hpp"
#include "strategies/mutation/MutationStrategy.hpp"
#include "strategies/selection/SelectionStrategy.hpp"
#include <memory>

struct ProcessConfig {
    std::shared_ptr<SelectionStrategy> selectionStrategy;
    std::shared_ptr<CrossoverStrategy> crossoverStrategy;
    std::shared_ptr<MutationStrategy>  mutationStrategy;
};
