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
    ProcessConfig    config_;
    mutable std::mt19937 rng_;
};
