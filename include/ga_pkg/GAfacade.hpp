#pragma once
#include <memory>

#include "ga_pkg/Problem.hpp"
#include "ga_pkg/Unit.hpp"
#include "ga_pkg/strategies/crossover/CrossoverStrategy.hpp"
#include "ga_pkg/strategies/mutation/MutationStrategy.hpp"
#include "ga_pkg/strategies/selection/SelectionStrategy.hpp"

class GAfacade
{
   public:
    // ── Fluent API：手動逐項組裝後呼叫 run(prototype) ──────────────────
    GAfacade& withSelection(std::shared_ptr<SelectionStrategy> strategy);
    GAfacade& withCrossover(std::shared_ptr<CrossoverStrategy> strategy);
    GAfacade& withMutation(std::shared_ptr<MutationStrategy> strategy);
    GAfacade& withPopulationSize(int size);
    GAfacade& withGenerations(int maxGenerations);

    std::shared_ptr<Unit> run(const Unit& prototype) const;

    // ── Problem API：傳入問題，由 GAfacade 呼叫其工廠方法完成組裝 ──────
    static std::shared_ptr<Unit> run(const Problem& problem);
    static void runAndPrint(const Problem& problem);

   private:
    std::shared_ptr<SelectionStrategy> selection_;
    std::shared_ptr<CrossoverStrategy> crossover_;
    std::shared_ptr<MutationStrategy> mutation_;
    int populationSize_ = 50;
    int generations_ = 100;
};
