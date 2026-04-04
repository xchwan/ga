#pragma once
#include <memory>
#include <random>
#include <vector>

#include "ga_pkg/Unit.hpp"

class SelectionStrategy
{
   public:
    virtual ~SelectionStrategy() = default;

    virtual std::vector<std::shared_ptr<Unit>> select(
        const std::vector<std::shared_ptr<Unit>>& population, std::mt19937& rng) const = 0;
};
