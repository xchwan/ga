#include "Process.hpp"

Process::Process(ProcessConfig config)
    : config_(std::move(config))
    , rng_(std::random_device{}())
{}

std::vector<std::shared_ptr<Unit>>
Process::selection(const std::vector<std::shared_ptr<Unit>>& population) const {
    if (population.empty()) return {};
    return config_.selectionStrategy->select(population, rng_);
}

std::vector<std::shared_ptr<Unit>>
Process::crossover(const std::vector<std::shared_ptr<Unit>>& parents) const {
    if (parents.empty()) return {};

    std::vector<std::shared_ptr<Unit>> offspring;
    offspring.reserve(parents.size());

    for (std::size_t i = 0; i + 1 < parents.size(); i += 2) {
        auto [c1, c2] = config_.crossoverStrategy->cross(parents[i], parents[i + 1], rng_);
        offspring.push_back(std::move(c1));
        offspring.push_back(std::move(c2));
    }

    // Odd-sized input: 最後一個無法配對的親代直接保留
    if (parents.size() % 2 != 0) offspring.push_back(parents.back());

    return offspring;
}

std::vector<std::shared_ptr<Unit>>
Process::mutation(const std::vector<std::shared_ptr<Unit>>& population) const {
    if (population.empty()) return {};

    std::vector<std::shared_ptr<Unit>> result;
    result.reserve(population.size());
    for (const auto& unit : population) {
        result.push_back(config_.mutationStrategy->mutate(unit, rng_));
    }
    return result;
}
