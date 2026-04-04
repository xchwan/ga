#pragma once
#include <optional>

#include "ga_pkg/strategies/selection/SelectionStrategy.hpp"

class RankSelection final : public SelectionStrategy
{
   public:
    // selectionSize = std::nullopt means select half of the input population
    explicit RankSelection(std::optional<int> selectionSize = std::nullopt);

    std::vector<std::shared_ptr<Unit>> select(const std::vector<std::shared_ptr<Unit>>& population,
                                              std::mt19937& rng) const override;

   private:
    std::optional<int> selectionSize_;
};
