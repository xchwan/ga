#pragma once
#include <optional>

#include "ga_pkg/strategies/selection/SelectionStrategy.hpp"

class TournamentSelection final : public SelectionStrategy
{
   public:
    // selectionSize = std::nullopt means select half of the input population
    explicit TournamentSelection(int tournamentSize = 2,
                                 std::optional<int> selectionSize = std::nullopt);

    std::vector<std::shared_ptr<Unit>> select(const std::vector<std::shared_ptr<Unit>>& population,
                                              std::mt19937& rng) const override;

   private:
    std::optional<int> selectionSize_;
    int tournamentSize_;
};
