#pragma once
#include "ga_pkg/GAProblem.hpp"

class OneMaxGAProblem : public GAProblem {
public:
    int    chromosomeLength = 16;
    int    tournamentSize   = 3;
    double mutationRate     = 0.02;

    OneMaxGAProblem() {
        populationSize = 20;
        generations    = 50;
    }

protected:
    std::shared_ptr<Unit>              createPrototype() const override;
    std::shared_ptr<SelectionStrategy> createSelection() const override;
    std::shared_ptr<CrossoverStrategy> createCrossover() const override;
    std::shared_ptr<MutationStrategy>  createMutation()  const override;
    void describe()                      const override;
    void printResult(const Unit& best)   const override;
};
