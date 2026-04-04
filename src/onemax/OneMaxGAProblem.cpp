#include "onemax/OneMaxGAProblem.hpp"
#include "ga_pkg.hpp"
#include "onemax/BitUnit.hpp"
#include <vector>

std::shared_ptr<Unit> OneMaxGAProblem::createPrototype() const {
    return std::make_shared<BitUnit>(
        std::make_shared<BinaryChromosome>(
            std::vector<bool>(static_cast<std::size_t>(chromosomeLength), false)));
}

std::shared_ptr<SelectionStrategy> OneMaxGAProblem::createSelection() const {
    return std::make_shared<TournamentSelection>(tournamentSize);
}

std::shared_ptr<CrossoverStrategy> OneMaxGAProblem::createCrossover() const {
    return std::make_shared<SinglePointCrossover>();
}

std::shared_ptr<MutationStrategy> OneMaxGAProblem::createMutation() const {
    return std::make_shared<RandomReplacementMutation>(mutationRate);
}
