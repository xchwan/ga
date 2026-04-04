#include "ga_pkg/Process.hpp"

#include <algorithm>

Process::Process(std::shared_ptr<SelectionStrategy> selection,
                 std::shared_ptr<CrossoverStrategy> crossover,
                 std::shared_ptr<MutationStrategy> mutation)
    : selection_(std::move(selection)),
      crossover_(std::move(crossover)),
      mutation_(std::move(mutation)),
      rng_(std::random_device{}())
{
}

std::vector<std::shared_ptr<Unit>> Process::selection(
    const std::vector<std::shared_ptr<Unit>>& population) const
{
    if (population.empty()) return {};
    return selection_->select(population, rng_);
}

std::vector<std::shared_ptr<Unit>> Process::crossover(
    const std::vector<std::shared_ptr<Unit>>& parents) const
{
    if (parents.empty()) return {};

    std::vector<std::shared_ptr<Unit>> offspring;
    offspring.reserve(parents.size());

    for (std::size_t i = 0; i + 1 < parents.size(); i += 2)
    {
        auto [c1, c2] = crossover_->cross(parents[i], parents[i + 1], rng_);
        offspring.push_back(std::move(c1));
        offspring.push_back(std::move(c2));
    }

    if (parents.size() % 2 != 0) offspring.push_back(parents.back());
    return offspring;
}

std::vector<std::shared_ptr<Unit>> Process::mutation(
    const std::vector<std::shared_ptr<Unit>>& population) const
{
    if (population.empty()) return {};

    std::vector<std::shared_ptr<Unit>> result;
    result.reserve(population.size());
    std::transform(population.begin(), population.end(), std::back_inserter(result),
                   [this](const auto& unit) { return mutation_->mutate(unit, rng_); });
    return result;
}
