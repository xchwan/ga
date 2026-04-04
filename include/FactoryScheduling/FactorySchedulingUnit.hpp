#pragma once
#include <memory>
#include <vector>

#include "FactoryScheduling/FactorySchedulingChromosome.hpp"
#include "ga_pkg/Unit.hpp"

// Factory scheduling individual
// Fitness = -makespan (smaller makespan is better; negated so GA maximizes)
//
// Simulation rules:
//   Machine 0: handles task A (1h) and task B (2h), with 2 workers
//   Machine 1: handles task B (2h) and task C (3h), with 2 workers
//   Task B can be processed by either machine; assigned to the machine whose earliest available worker is sooner
//   Workers on the same machine take tasks in sequence; the worker with the earliest finish time is chosen
class FactorySchedulingUnit final : public Unit
{
   public:
    explicit FactorySchedulingUnit(std::shared_ptr<Chromosome> chrom);

    double fitness() const override;
    std::shared_ptr<Chromosome> chromosome() const override;
    std::shared_ptr<Unit> withChromosome(std::shared_ptr<Chromosome> chrom) const override;
    std::vector<std::shared_ptr<Unit>> generateUnits(int count) const override;

   private:
    std::shared_ptr<Chromosome> chrom_;

    // Simulate the schedule and return the makespan
    static double simulate(const std::vector<int>& genes);
};
