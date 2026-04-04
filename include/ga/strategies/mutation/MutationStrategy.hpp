#pragma once
#include "ga/Unit.hpp"
#include <memory>
#include <random>

class MutationStrategy {
public:
    virtual ~MutationStrategy() = default;

    virtual std::shared_ptr<Unit>
    mutate(const std::shared_ptr<Unit>& unit, std::mt19937& rng) const = 0;
};
