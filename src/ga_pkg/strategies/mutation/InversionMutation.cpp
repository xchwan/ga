#include "ga_pkg/strategies/mutation/InversionMutation.hpp"

std::shared_ptr<Unit> InversionMutation::mutate(const std::shared_ptr<Unit>& unit,
                                                std::mt19937& rng) const
{
    auto chrom = unit->chromosome();
    if (chrom->size() < 2) return unit;

    std::uniform_int_distribution<std::size_t> dist(0, chrom->size() - 1);
    std::size_t p1 = dist(rng), p2 = dist(rng);
    if (p1 > p2) std::swap(p1, p2);

    return unit->withChromosome(chrom->invert(p1, p2));
}
