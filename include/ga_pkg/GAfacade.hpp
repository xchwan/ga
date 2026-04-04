#pragma once
#include "ga_pkg/Unit.hpp"
#include "ga_pkg/strategies/crossover/CrossoverStrategy.hpp"
#include "ga_pkg/strategies/mutation/MutationStrategy.hpp"
#include "ga_pkg/strategies/selection/SelectionStrategy.hpp"
#include <memory>

class GAfacade {
public:
    GAfacade& withSelection(std::shared_ptr<SelectionStrategy> strategy);
    GAfacade& withCrossover(std::shared_ptr<CrossoverStrategy> strategy);
    GAfacade& withMutation(std::shared_ptr<MutationStrategy> strategy);
    GAfacade& withPopulationSize(int size);
    GAfacade& withGenerations(int maxGenerations);

    // 執行 GA 並回傳最佳個體
    std::shared_ptr<Unit> run(const Unit& prototype) const;

private:
    std::shared_ptr<SelectionStrategy> selection_;
    std::shared_ptr<CrossoverStrategy> crossover_;
    std::shared_ptr<MutationStrategy>  mutation_;
    int populationSize_ = 50;
    int generations_    = 100;
};
