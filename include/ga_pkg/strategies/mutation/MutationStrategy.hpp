#pragma once
#include <memory>
#include <random>

#include "ga_pkg/Unit.hpp"

class MutationStrategy
{
   public:
    virtual ~MutationStrategy() = default;

    virtual std::shared_ptr<Unit> mutate(const std::shared_ptr<Unit>& unit,
                                         std::mt19937& rng) const = 0;
};
