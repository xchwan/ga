#pragma once
#include "ga_pkg/strategies/selection/SelectionStrategy.hpp"

class RankSelection final : public SelectionStrategy {
public:
    // selectionSize = 0 表示選取輸入種群的一半
    explicit RankSelection(int selectionSize = 0);

    std::vector<std::shared_ptr<Unit>>
    select(const std::vector<std::shared_ptr<Unit>>& population, std::mt19937& rng) const override;

private:
    int selectionSize_;
};
