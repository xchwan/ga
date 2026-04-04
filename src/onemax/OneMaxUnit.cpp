#include "onemax/OneMaxUnit.hpp"

#include <numeric>
#include <random>

OneMaxUnit::OneMaxUnit(std::shared_ptr<Chromosome> chrom) : chrom_(std::move(chrom)) {}

double OneMaxUnit::fitness() const
{
    const auto& genes = static_cast<const OneMaxChromosome&>(*chrom_).genes();
    return static_cast<double>(std::accumulate(genes.begin(), genes.end(), 0));
}

std::shared_ptr<Chromosome> OneMaxUnit::chromosome() const
{
    return chrom_;
}

std::shared_ptr<Unit> OneMaxUnit::withChromosome(std::shared_ptr<Chromosome> chrom) const
{
    return std::make_shared<OneMaxUnit>(std::move(chrom));
}

std::vector<std::shared_ptr<Unit>> OneMaxUnit::generateUnits(int count) const
{
    std::mt19937 rng(std::random_device{}());
    std::bernoulli_distribution coin(0.5);
    std::size_t len = chrom_->size();

    std::vector<std::shared_ptr<Unit>> population;
    population.reserve(static_cast<std::size_t>(count));
    for (int i = 0; i < count; ++i)
    {
        std::vector<bool> genes(len);
        for (std::size_t j = 0; j < len; ++j) genes[j] = coin(rng);
        population.push_back(
            std::make_shared<OneMaxUnit>(std::make_shared<OneMaxChromosome>(std::move(genes))));
    }
    return population;
}
