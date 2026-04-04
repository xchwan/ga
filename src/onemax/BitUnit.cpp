#include "onemax/BitUnit.hpp"
#include <random>

BitUnit::BitUnit(std::shared_ptr<Chromosome> chrom) : chrom_(std::move(chrom)) {}

double BitUnit::fitness() const {
    const auto& genes = static_cast<const BinaryChromosome&>(*chrom_).genes();
    int count = 0;
    for (bool b : genes) count += b ? 1 : 0;
    return static_cast<double>(count);
}

std::shared_ptr<Chromosome> BitUnit::chromosome() const { return chrom_; }

std::shared_ptr<Unit> BitUnit::withChromosome(std::shared_ptr<Chromosome> chrom) const {
    return std::make_shared<BitUnit>(std::move(chrom));
}

std::vector<std::shared_ptr<Unit>> BitUnit::generateUnits(int count) const {
    std::mt19937 rng(std::random_device{}());
    std::bernoulli_distribution coin(0.5);
    std::size_t len = chrom_->size();

    std::vector<std::shared_ptr<Unit>> population;
    population.reserve(static_cast<std::size_t>(count));
    for (int i = 0; i < count; ++i) {
        std::vector<bool> genes(len);
        for (std::size_t j = 0; j < len; ++j) genes[j] = coin(rng);
        population.push_back(std::make_shared<BitUnit>(
            std::make_shared<BinaryChromosome>(std::move(genes))));
    }
    return population;
}
