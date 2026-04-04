#pragma once
#include "ga/strategies/crossover/CrossoverStrategy.hpp"

class SinglePointCrossover final : public CrossoverStrategy {
public:
    std::pair<std::shared_ptr<Unit>, std::shared_ptr<Unit>>
    cross(const std::shared_ptr<Unit>& a,
          const std::shared_ptr<Unit>& b,
          std::mt19937& rng) const override;
};
