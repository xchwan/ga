#include "ga_pkg/strategies/crossover/UniformCrossover.hpp"
#include <stdexcept>
#include <vector>

std::pair<std::shared_ptr<Unit>, std::shared_ptr<Unit>>
UniformCrossover::cross(const std::shared_ptr<Unit>& a,
                         const std::shared_ptr<Unit>& b,
                         std::mt19937& rng) const {
    auto chromA = a->chromosome();
    auto chromB = b->chromosome();
    std::size_t len = chromA->size();
    if (len != chromB->size())
        throw std::invalid_argument("chromosome size mismatch in crossover");

    std::uniform_int_distribution<int> coin(0, 1);
    std::vector<bool> mask(len);
    for (std::size_t i = 0; i < len; ++i) mask[i] = (coin(rng) == 1);

    return {
        a->withChromosome(chromA->recombine(*chromB, mask)),
        b->withChromosome(chromB->recombine(*chromA, mask))
    };
}
