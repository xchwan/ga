#include "GeneticAlgorithm.hpp"
#include "Process.hpp"
#include "ProcessConfig.hpp"
#include <algorithm>
#include <stdexcept>

GeneticAlgorithm& GeneticAlgorithm::withSelection(std::shared_ptr<SelectionStrategy> strategy) {
    selection_ = std::move(strategy);
    return *this;
}

GeneticAlgorithm& GeneticAlgorithm::withCrossover(std::shared_ptr<CrossoverStrategy> strategy) {
    crossover_ = std::move(strategy);
    return *this;
}

GeneticAlgorithm& GeneticAlgorithm::withMutation(std::shared_ptr<MutationStrategy> strategy) {
    mutation_ = std::move(strategy);
    return *this;
}

GeneticAlgorithm& GeneticAlgorithm::withPopulationSize(int size) {
    populationSize_ = size;
    return *this;
}

GeneticAlgorithm& GeneticAlgorithm::withGenerations(int maxGenerations) {
    generations_ = maxGenerations;
    return *this;
}

std::shared_ptr<Unit> GeneticAlgorithm::run(const Unit& prototype) const {
    if (!selection_ || !crossover_ || !mutation_)
        throw std::logic_error("GeneticAlgorithm: selection, crossover and mutation must all be set before run()");

    Process process(ProcessConfig{selection_, crossover_, mutation_});
    auto population = prototype.generateUnits(populationSize_);

    for (int gen = 0; gen < generations_; ++gen) {
        auto selected  = process.selection(population);
        auto offspring = process.crossover(selected);
        auto mutated   = process.mutation(offspring);

        population = std::move(mutated);
        while (static_cast<int>(population.size()) < populationSize_)
            population.push_back(prototype.generateUnits(1).front());
    }

    return *std::max_element(population.begin(), population.end(),
        [](const auto& a, const auto& b) { return a->fitness() < b->fitness(); });
}
