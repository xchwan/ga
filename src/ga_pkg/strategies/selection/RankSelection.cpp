#include "ga_pkg/strategies/selection/RankSelection.hpp"

#include <algorithm>
#include <numeric>

RankSelection::RankSelection(std::optional<int> selectionSize) : selectionSize_(selectionSize) {}

std::vector<std::shared_ptr<Unit>> RankSelection::select(
    const std::vector<std::shared_ptr<Unit>>& population, std::mt19937& rng) const
{
    if (population.empty()) return {};

    int n = selectionSize_.value_or(static_cast<int>(population.size() / 2));
    if (n <= 0) return {};

    std::vector<int> indices(population.size());
    std::iota(indices.begin(), indices.end(), 0);
    std::sort(indices.begin(), indices.end(),
              [&](int a, int b)
              {
                  return population[static_cast<std::size_t>(a)]->fitness() >
                         population[static_cast<std::size_t>(b)]->fitness();
              });

    int sz = static_cast<int>(population.size());
    std::vector<int> weights(static_cast<std::size_t>(sz));
    for (int i = 0; i < sz; ++i)
    {
        weights[static_cast<std::size_t>(indices[i])] = sz - i;
    }

    std::discrete_distribution<int> dist(weights.begin(), weights.end());

    std::vector<std::shared_ptr<Unit>> selected;
    selected.reserve(static_cast<std::size_t>(n));
    for (int i = 0; i < n; ++i)
    {
        selected.push_back(population[static_cast<std::size_t>(dist(rng))]);
    }
    return selected;
}
