#include "ga_pkg.hpp"
#include "onemax/BitUnit.hpp"
#include <iostream>
#include <memory>
#include <vector>

int main() {
    BitUnit prototype(std::make_shared<BinaryChromosome>(std::vector<bool>(16, false)));

    auto best = GeneticAlgorithm()
        .withSelection(std::make_shared<TournamentSelection>(0, 3))
        .withCrossover(std::make_shared<SinglePointCrossover>())
        .withMutation(std::make_shared<RandomReplacementMutation>(0.02))
        .withPopulationSize(20)
        .withGenerations(50)
        .run(prototype);

    std::cout << "Best fitness: " << best->fitness() << '\n';
    return 0;
}
