#include "onemax/OneMaxProblem.hpp"

#include <iostream>
#include <vector>

#include "ga_pkg.hpp"
#include "onemax/OneMaxUnit.hpp"

std::shared_ptr<Unit> OneMaxProblem::createPrototype() const
{
    return std::make_shared<OneMaxUnit>(std::make_shared<OneMaxChromosome>(
        std::vector<bool>(static_cast<std::size_t>(chromosomeLength), false)));
}

std::shared_ptr<SelectionStrategy> OneMaxProblem::createSelection() const
{
    return std::make_shared<TournamentSelection>(tournamentSize);
}

std::shared_ptr<CrossoverStrategy> OneMaxProblem::createCrossover() const
{
    return std::make_shared<SinglePointCrossover>();
}

std::shared_ptr<MutationStrategy> OneMaxProblem::createMutation() const
{
    return std::make_shared<RandomReplacementMutation>(mutationRate);
}

void OneMaxProblem::describe() const
{
    std::cout << "┌─────────────────────────────────────────────────┐\n"
              << "│              OneMax Maximization Problem        │\n"
              << "└─────────────────────────────────────────────────┘\n"
              << "Goal: find a binary string of all 1s\n"
              << "Chromosome: binary array of length " << chromosomeLength << " (0 or 1)\n"
              << "Fitness: number of 1s in the string (best = " << chromosomeLength << ")\n"
              << "Strategy: Tournament Selection(k=" << tournamentSize << ") + Single-Point Crossover"
              << " + Random Replacement Mutation(rate=" << mutationRate << ")\n"
              << "Population size: " << populationSize << ", Generations: " << generations << '\n';
}

void OneMaxProblem::printResult(const Unit& best) const
{
    const auto& genes = static_cast<const OneMaxChromosome&>(*best.chromosome()).genes();

    std::cout << "── Result ──\nBest chromosome: [";
    for (std::size_t i = 0; i < genes.size(); ++i)
    {
        if (i) std::cout << ',';
        std::cout << (genes[i] ? '1' : '0');
    }
    std::cout << "]\n"
              << "Fitness (number of 1s): " << static_cast<int>(best.fitness()) << " / "
              << chromosomeLength << '\n';
}
