#pragma once
#include "ga_pkg/Problem.hpp"

class OneMaxProblem : public Problem {
public:
    int    chromosomeLength = 16;
    int    tournamentSize   = 3;
    double mutationRate     = 0.02;

    OneMaxProblem() {
        populationSize = 20;
        generations    = 50;
    }

public:
    std::shared_ptr<Unit>              createPrototype() const override;
    std::shared_ptr<SelectionStrategy> createSelection() const override;
    std::shared_ptr<CrossoverStrategy> createCrossover() const override;
    std::shared_ptr<MutationStrategy>  createMutation()  const override;
    void describe()                      const override;
    void printResult(const Unit& best)   const override;
};
