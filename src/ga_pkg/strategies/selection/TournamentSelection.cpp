#include "ga_pkg/strategies/selection/TournamentSelection.hpp"
#include <algorithm>

TournamentSelection::TournamentSelection(int tournamentSize, std::optional<int> selectionSize)
    : selectionSize_(selectionSize), tournamentSize_(tournamentSize) {}

std::vector<std::shared_ptr<Unit>>
TournamentSelection::select(const std::vector<std::shared_ptr<Unit>>& population,
                             std::mt19937& rng) const {
    if (population.empty()) return {};

    int n        = selectionSize_.value_or(static_cast<int>(population.size() / 2));
    int poolSize = std::min(tournamentSize_, static_cast<int>(population.size()));
    if (n <= 0) return {};

    std::uniform_int_distribution<int> dist(0, static_cast<int>(population.size()) - 1);

    std::vector<std::shared_ptr<Unit>> selected;
    selected.reserve(static_cast<std::size_t>(n));

    for (int i = 0; i < n; ++i) {
        std::shared_ptr<Unit> best;
        for (int j = 0; j < poolSize; ++j) {
            const auto& candidate = population[static_cast<std::size_t>(dist(rng))];
            if (!best || candidate->fitness() > best->fitness()) best = candidate;
        }
        selected.push_back(best);
    }
    return selected;
}
