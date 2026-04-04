#pragma once
#include "ga_pkg/strategies/mutation/MutationStrategy.hpp"

class RandomReplacementMutation final : public MutationStrategy
{
   public:
    explicit RandomReplacementMutation(double mutationRate = 0.01);

    std::shared_ptr<Unit> mutate(const std::shared_ptr<Unit>& unit,
                                 std::mt19937& rng) const override;

   private:
    double mutationRate_;
};
