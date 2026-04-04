#include "ga_pkg/GAfacade.hpp"

#include <algorithm>
#include <iostream>
#include <stdexcept>

#include "ga_pkg/Process.hpp"

GAfacade& GAfacade::withSelection(std::shared_ptr<SelectionStrategy> strategy)
{
    selection_ = std::move(strategy);
    return *this;
}

GAfacade& GAfacade::withCrossover(std::shared_ptr<CrossoverStrategy> strategy)
{
    crossover_ = std::move(strategy);
    return *this;
}

GAfacade& GAfacade::withMutation(std::shared_ptr<MutationStrategy> strategy)
{
    mutation_ = std::move(strategy);
    return *this;
}

GAfacade& GAfacade::withPopulationSize(int size)
{
    populationSize_ = size;
    return *this;
}

GAfacade& GAfacade::withGenerations(int maxGenerations)
{
    generations_ = maxGenerations;
    return *this;
}

std::shared_ptr<Unit> GAfacade::run(const Unit& prototype) const
{
    if (!selection_ || !crossover_ || !mutation_)
        throw std::logic_error(
            "GAfacade: selection, crossover and mutation must all be set before run()");

    Process process(selection_, crossover_, mutation_);
    auto population = prototype.generateUnits(populationSize_);

    for (int gen = 0; gen < generations_; ++gen)
    {
        auto selected = process.selection(population);
        auto offspring = process.crossover(selected);
        auto mutated = process.mutation(offspring);

        population = std::move(mutated);
        while (static_cast<int>(population.size()) < populationSize_)
            population.push_back(prototype.generateUnits(1).front());
    }

    return *std::max_element(population.begin(), population.end(), [](const auto& a, const auto& b)
                             { return a->fitness() < b->fitness(); });
}

// Assemble a fully configured GAfacade using the Problem's factory methods, then run
std::shared_ptr<Unit> GAfacade::run(const Problem& problem)
{
    return GAfacade{}
        .withSelection(problem.createSelection())
        .withCrossover(problem.createCrossover())
        .withMutation(problem.createMutation())
        .withPopulationSize(problem.populationSize)
        .withGenerations(problem.generations)
        .run(*problem.createPrototype());
}

// describe → run → printResult (sequence of operations)
void GAfacade::runAndPrint(const Problem& problem)
{
    problem.describe();
    auto best = run(problem);
    problem.printResult(*best);
    std::cout << '\n';
}
