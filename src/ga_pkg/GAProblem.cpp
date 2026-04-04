#include "ga_pkg/GAProblem.hpp"
#include "ga_pkg/GAfacade.hpp"

std::shared_ptr<Unit> GAProblem::run() const {
    auto prototype = createPrototype();
    return GAfacade()
        .withSelection(createSelection())
        .withCrossover(createCrossover())
        .withMutation(createMutation())
        .withPopulationSize(populationSize)
        .withGenerations(generations)
        .run(*prototype);
}
