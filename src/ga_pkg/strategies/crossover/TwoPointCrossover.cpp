#include "ga_pkg/strategies/crossover/TwoPointCrossover.hpp"
#include <stdexcept>
#include <vector>

std::pair<std::shared_ptr<Unit>, std::shared_ptr<Unit>>
TwoPointCrossover::cross(const std::shared_ptr<Unit>& a,
                          const std::shared_ptr<Unit>& b,
                          std::mt19937& rng) const {
    auto chromA = a->chromosome();
    auto chromB = b->chromosome();
    std::size_t len = chromA->size();
    if (len != chromB->size())
        throw std::invalid_argument("chromosome size mismatch in crossover");
    if (len < 2) return {a, b};

    std::uniform_int_distribution<std::size_t> dist(0, len - 1);
    std::size_t p1 = dist(rng), p2 = dist(rng);
    if (p1 > p2) std::swap(p1, p2);

    std::vector<bool> mask(len, true);
    for (std::size_t i = p1; i <= p2; ++i) mask[i] = false;

    return {
        a->withChromosome(chromA->recombine(*chromB, mask)),
        b->withChromosome(chromB->recombine(*chromA, mask))
    };
}
