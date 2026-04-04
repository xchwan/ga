#pragma once
#include "ga_pkg/Unit.hpp"
#include <memory>
#include <random>
#include <utility>

class CrossoverStrategy {
public:
    virtual ~CrossoverStrategy() = default;

    virtual std::pair<std::shared_ptr<Unit>, std::shared_ptr<Unit>>
    cross(const std::shared_ptr<Unit>& a,
          const std::shared_ptr<Unit>& b,
          std::mt19937& rng) const = 0;
};
