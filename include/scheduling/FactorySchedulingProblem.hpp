#pragma once
#include "ga_pkg/GAProblem.hpp"

// 工廠生產排程 GA 問題
// 策略組合：Rank Selection + Two-Point Crossover + Inversion Mutation
class FactorySchedulingProblem : public GAProblem {
public:
    FactorySchedulingProblem() {
        populationSize = 100;
        generations    = 200;
    }

protected:
    std::shared_ptr<Unit>              createPrototype() const override;
    std::shared_ptr<SelectionStrategy> createSelection() const override;
    std::shared_ptr<CrossoverStrategy> createCrossover() const override;
    std::shared_ptr<MutationStrategy>  createMutation()  const override;
    void describe()                      const override;
    void printResult(const Unit& best)   const override;
};
