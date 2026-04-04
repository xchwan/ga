#include "FactoryScheduling/FactorySchedulingProblem.hpp"

#include <array>
#include <iostream>
#include <vector>

#include "FactoryScheduling/FactorySchedulingChromosome.hpp"
#include "FactoryScheduling/FactorySchedulingUnit.hpp"
#include "ga_pkg.hpp"

std::shared_ptr<Unit> FactorySchedulingProblem::createPrototype() const
{
    // Initial genes are all A (actual initialization with random shuffling is handled by generateUnits)
    std::vector<int> base;
    base.reserve(FactorySchedulingChromosome::TOTAL);
    for (int i = 0; i < FactorySchedulingChromosome::COUNT_A; ++i) base.push_back(0);
    for (int i = 0; i < FactorySchedulingChromosome::COUNT_B; ++i) base.push_back(1);
    for (int i = 0; i < FactorySchedulingChromosome::COUNT_C; ++i) base.push_back(2);
    return std::make_shared<FactorySchedulingUnit>(
        std::make_shared<FactorySchedulingChromosome>(std::move(base)));
}

std::shared_ptr<SelectionStrategy> FactorySchedulingProblem::createSelection() const
{
    return std::make_shared<RankSelection>();
}

std::shared_ptr<CrossoverStrategy> FactorySchedulingProblem::createCrossover() const
{
    return std::make_shared<TwoPointCrossover>();
}

std::shared_ptr<MutationStrategy> FactorySchedulingProblem::createMutation() const
{
    return std::make_shared<InversionMutation>();
}

void FactorySchedulingProblem::describe() const
{
    std::cout << "┌─────────────────────────────────────────────────────────┐\n"
              << "│             Factory Production Scheduling Problem       │\n"
              << "└─────────────────────────────────────────────────────────┘\n"
              << "Scenario: factory must complete " << FactorySchedulingChromosome::TOTAL
              << " tasks, goal is to minimize makespan\n"
              << '\n'
              << "Task types:\n"
              << "  A: " << FactorySchedulingChromosome::COUNT_A
              << " tasks, 1 hour each, can only run on machine 0\n"
              << "  B: " << FactorySchedulingChromosome::COUNT_B
              << " tasks, 2 hours each, can run on machine 0 or 1\n"
              << "  C: " << FactorySchedulingChromosome::COUNT_C
              << " tasks, 3 hours each, can only run on machine 1\n"
              << '\n'
              << "Machine configuration:\n"
              << "  Machine 0 (handles A, B): 2 workers\n"
              << "  Machine 1 (handles B, C): 2 workers\n"
              << "  Workers on the same machine operate independently, one task at a time\n"
              << '\n'
              << "Chromosome: execution order of 600 tasks (permutation encoding, A/B/C counts preserved)\n"
              << "Fitness: -Makespan (higher is better, i.e. shorter completion time)\n"
              << "Strategy: Rank Selection + Two-Point Crossover + Inversion Mutation\n"
              << "      ↑ auto-repair after crossover to maintain A/B/C counts at 100/200/300\n"
              << "Population size: " << populationSize << ", Generations: " << generations << '\n';
}

void FactorySchedulingProblem::printResult(const Unit& best) const
{
    double makespan = -best.fitness();

    // Count the distribution of task-to-machine assignments in the best solution
    const auto& genes = static_cast<const FactorySchedulingChromosome&>(*best.chromosome()).genes();
    int bOnM0 = 0, bOnM1 = 0;
    // Re-simulate to obtain task B assignment (simple heuristic: B goes to the less loaded machine first)
    std::array<double, 2> machineLoad = {0.0, 0.0};
    for (int task : genes)
    {
        if (task == 0)
        {
            machineLoad[0] += 1.0;
        }
        else if (task == 2)
        {
            machineLoad[1] += 3.0;
        }
        else
        {
            if (machineLoad[0] <= machineLoad[1])
            {
                machineLoad[0] += 2.0;
                ++bOnM0;
            }
            else
            {
                machineLoad[1] += 2.0;
                ++bOnM1;
            }
        }
    }

    std::cout << "── Result ──\n"
              << "Best Makespan: " << makespan << " hours\n"
              << '\n'
              << "Task assignment overview:\n"
              << "  Machine 0: A×" << FactorySchedulingChromosome::COUNT_A << " + B×" << bOnM0
              << "  → total workload " << (FactorySchedulingChromosome::COUNT_A * 1 + bOnM0 * 2)
              << " hours\n"
              << "  Machine 1: B×" << bOnM1 << " + C×" << FactorySchedulingChromosome::COUNT_C
              << "  → total workload " << (bOnM1 * 2 + FactorySchedulingChromosome::COUNT_C * 3)
              << " hours\n"
              << '\n'
              << "Theoretical lower bound: max(machine 0 total ÷ 2 workers, machine 1 total ÷ 2 workers)\n"
              << "         ≥ " << (FactorySchedulingChromosome::COUNT_C * 3) / 2
              << " hours (C tasks alone require " << FactorySchedulingChromosome::COUNT_C * 3
              << "h ÷ 2 workers)\n";
}
