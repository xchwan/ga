#pragma once
#include "ga_pkg/strategies/mutation/MutationStrategy.hpp"

class InversionMutation final : public MutationStrategy
{
   public:
    std::shared_ptr<Unit> mutate(const std::shared_ptr<Unit>& unit,
                                 std::mt19937& rng) const override;
};
