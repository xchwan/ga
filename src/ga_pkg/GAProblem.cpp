#include "ga_pkg/GAProblem.hpp"
#include "ga_pkg/GAfacade.hpp"
#include <iostream>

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

void GAProblem::runAndPrint() const {
    describe();
    auto best = run();
    printResult(*best);
    std::cout << '\n';
}
