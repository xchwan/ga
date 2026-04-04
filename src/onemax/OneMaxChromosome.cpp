#include "onemax/OneMaxChromosome.hpp"

OneMaxChromosome::OneMaxChromosome(std::vector<bool> genes) : genes_(std::move(genes)) {}

std::size_t OneMaxChromosome::size() const
{
    return genes_.size();
}

std::shared_ptr<Chromosome> OneMaxChromosome::recombine(const Chromosome& other,
                                                        const std::vector<bool>& mask) const
{
    const auto& o = static_cast<const OneMaxChromosome&>(other);
    std::vector<bool> newGenes(genes_.size());
    for (std::size_t i = 0; i < genes_.size(); ++i)
        newGenes[i] = mask[i] ? genes_[i] : o.genes_[i];
    return std::make_shared<OneMaxChromosome>(std::move(newGenes));
}

std::shared_ptr<Chromosome> OneMaxChromosome::mutateAt(
    const std::vector<std::size_t>& indices) const
{
    auto newGenes = genes_;
    for (std::size_t idx : indices) newGenes[idx] = !newGenes[idx];
    return std::make_shared<OneMaxChromosome>(std::move(newGenes));
}

std::shared_ptr<Chromosome> OneMaxChromosome::invert(std::size_t from, std::size_t to) const
{
    auto newGenes = genes_;
    std::reverse(newGenes.begin() + static_cast<std::ptrdiff_t>(from),
                 newGenes.begin() + static_cast<std::ptrdiff_t>(to) + 1);
    return std::make_shared<OneMaxChromosome>(std::move(newGenes));
}

const std::vector<bool>& OneMaxChromosome::genes() const
{
    return genes_;
}
