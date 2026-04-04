#include "ga_pkg/strategies/mutation/RandomReplacementMutation.hpp"

#include <vector>

RandomReplacementMutation::RandomReplacementMutation(double mutationRate)
    : mutationRate_(mutationRate)
{
}

std::shared_ptr<Unit> RandomReplacementMutation::mutate(const std::shared_ptr<Unit>& unit,
                                                        std::mt19937& rng) const
{
    auto chrom = unit->chromosome();
    std::bernoulli_distribution flip(mutationRate_);

    std::vector<std::size_t> indices;
    for (std::size_t i = 0; i < chrom->size(); ++i)
    {
        if (flip(rng)) indices.push_back(i);
    }
    return unit->withChromosome(chrom->mutateAt(indices));
}
