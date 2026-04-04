#pragma once
#include "ga_pkg/Unit.hpp"
#include <memory>
#include <random>
#include <vector>

class SelectionStrategy {
public:
    virtual ~SelectionStrategy() = default;

    virtual std::vector<std::shared_ptr<Unit>>
    select(const std::vector<std::shared_ptr<Unit>>& population, std::mt19937& rng) const = 0;
};
