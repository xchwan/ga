#pragma once
#include "ga_pkg/strategies/selection/SelectionStrategy.hpp"

class TournamentSelection final : public SelectionStrategy {
public:
    // selectionSize = 0 表示選取輸入種群的一半
    explicit TournamentSelection(int selectionSize = 0, int tournamentSize = 2);

    std::vector<std::shared_ptr<Unit>>
    select(const std::vector<std::shared_ptr<Unit>>& population, std::mt19937& rng) const override;

private:
    int selectionSize_;
    int tournamentSize_;
};
