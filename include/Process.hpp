#pragma once
#include "ProcessConfig.hpp"
#include "Unit.hpp"
#include <memory>
#include <random>
#include <vector>

class Process {
public:
    explicit Process(ProcessConfig config);

    std::vector<std::shared_ptr<Unit>>
    selection(const std::vector<std::shared_ptr<Unit>>& population) const;

    std::vector<std::shared_ptr<Unit>>
    crossover(const std::vector<std::shared_ptr<Unit>>& parents) const;

    std::vector<std::shared_ptr<Unit>>
    mutation(const std::vector<std::shared_ptr<Unit>>& population) const;

private:
    ProcessConfig config_;
    mutable std::mt19937 rng_;  // mutable: const methods still need to advance RNG state

    std::vector<std::shared_ptr<Unit>>
    tournamentSelection(const std::vector<std::shared_ptr<Unit>>& pop, int n) const;

    std::vector<std::shared_ptr<Unit>>
    rankSelection(const std::vector<std::shared_ptr<Unit>>& pop, int n) const;

    std::pair<std::shared_ptr<Unit>, std::shared_ptr<Unit>>
    singlePointCrossover(const std::shared_ptr<Unit>& a, const std::shared_ptr<Unit>& b) const;

    std::pair<std::shared_ptr<Unit>, std::shared_ptr<Unit>>
    twoPointCrossover(const std::shared_ptr<Unit>& a, const std::shared_ptr<Unit>& b) const;

    std::pair<std::shared_ptr<Unit>, std::shared_ptr<Unit>>
    uniformCrossover(const std::shared_ptr<Unit>& a, const std::shared_ptr<Unit>& b) const;

    std::shared_ptr<Unit>
    randomReplacementMutation(const std::shared_ptr<Unit>& unit) const;

    std::shared_ptr<Unit>
    inversionMutation(const std::shared_ptr<Unit>& unit) const;
};
