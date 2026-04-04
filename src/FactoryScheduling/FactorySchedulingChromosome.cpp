#include "FactoryScheduling/FactorySchedulingChromosome.hpp"

#include <algorithm>
#include <array>
#include <cassert>

FactorySchedulingChromosome::FactorySchedulingChromosome(std::vector<int> genes)
    : genes_(std::move(genes))
{
}

std::size_t FactorySchedulingChromosome::size() const
{
    return genes_.size();
}

const std::vector<int>& FactorySchedulingChromosome::genes() const
{
    return genes_;
}

// Post-crossover repair:
//   1. Compose the child according to the mask
//   2. Count actual quantities per type vs targets {100, 200, 300}
//   3. Collect positions with excess types and fill them with deficient types (in order)
std::shared_ptr<Chromosome> FactorySchedulingChromosome::recombine(
    const Chromosome& other, const std::vector<bool>& mask) const
{
    const auto& o = static_cast<const FactorySchedulingChromosome&>(other);
    std::vector<int> child(genes_.size());
    for (std::size_t i = 0; i < genes_.size(); ++i) child[i] = mask[i] ? genes_[i] : o.genes_[i];

    // Repair: maintain A=100, B=200, C=300
    const std::array<int, 3> targets = {COUNT_A, COUNT_B, COUNT_C};
    std::array<int, 3> counts = {0, 0, 0};
    for (int g : child) counts[static_cast<std::size_t>(g)]++;

    // Collect positions of excess types
    std::vector<std::size_t> excess_pos;
    excess_pos.reserve(64);
    for (std::size_t i = 0; i < child.size(); ++i)
    {
        int t = child[i];
        if (counts[t] > targets[t])
        {
            counts[t]--;
            excess_pos.push_back(i);
        }
    }

    // Build the list of types that need to be filled in
    std::vector<int> needed;
    needed.reserve(excess_pos.size());
    for (int t = 0; t < 3; ++t)
        for (int j = counts[t]; j < targets[t]; ++j) needed.push_back(t);

    // Fill excess positions with the deficient types
    assert(needed.size() == excess_pos.size());
    for (std::size_t i = 0; i < excess_pos.size(); ++i) child[excess_pos[i]] = needed[i];

    return std::make_shared<FactorySchedulingChromosome>(std::move(child));
}

// Mutation: pair up indices and swap each pair's values (preserves per-type counts)
// If the number of indices is odd, the last one is ignored
std::shared_ptr<Chromosome> FactorySchedulingChromosome::mutateAt(
    const std::vector<std::size_t>& indices) const
{
    auto newGenes = genes_;
    std::size_t n = indices.size();
    for (std::size_t i = 0; i + 1 < n; i += 2)
    {
        std::swap(newGenes[indices[i]], newGenes[indices[i + 1]]);
    }
    return std::make_shared<FactorySchedulingChromosome>(std::move(newGenes));
}

// Invert the [from, to] segment (reordering only; does not change per-type totals)
std::shared_ptr<Chromosome> FactorySchedulingChromosome::invert(std::size_t from,
                                                                std::size_t to) const
{
    auto newGenes = genes_;
    std::reverse(newGenes.begin() + static_cast<std::ptrdiff_t>(from),
                 newGenes.begin() + static_cast<std::ptrdiff_t>(to) + 1);
    return std::make_shared<FactorySchedulingChromosome>(std::move(newGenes));
}
