#pragma once
#include "ga_pkg/Problem.hpp"

// Factory production scheduling GA problem
// Strategy combination: Rank Selection + Two-Point Crossover + Inversion Mutation
class FactorySchedulingProblem : public Problem
{
   public:
    FactorySchedulingProblem()
    {
        populationSize = 100;
        generations = 200;
    }

   public:
    std::shared_ptr<Unit> createPrototype() const override;
    std::shared_ptr<SelectionStrategy> createSelection() const override;
    std::shared_ptr<CrossoverStrategy> createCrossover() const override;
    std::shared_ptr<MutationStrategy> createMutation() const override;
    void describe() const override;
    void printResult(const Unit& best) const override;
};
