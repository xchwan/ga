#include "ga_pkg.hpp"  // 唯一需要的 include
#include <algorithm>
#include <iostream>
#include <memory>
#include <random>
#include <vector>

// ─── Concrete Chromosome: Binary ─────────────────────────────────────────────

class BinaryChromosome final : public Chromosome {
public:
    explicit BinaryChromosome(std::vector<bool> genes) : genes_(std::move(genes)) {}

    std::size_t size() const override { return genes_.size(); }

    std::shared_ptr<Chromosome>
    recombine(const Chromosome& other, const std::vector<bool>& mask) const override {
        const auto& o = static_cast<const BinaryChromosome&>(other);
        std::vector<bool> genes(genes_.size());
        for (std::size_t i = 0; i < genes_.size(); ++i)
            genes[i] = mask[i] ? genes_[i] : o.genes_[i];
        return std::make_shared<BinaryChromosome>(std::move(genes));
    }

    std::shared_ptr<Chromosome>
    mutateAt(const std::vector<std::size_t>& indices) const override {
        auto genes = genes_;
        for (std::size_t idx : indices) genes[idx] = !genes[idx];
        return std::make_shared<BinaryChromosome>(std::move(genes));
    }

    std::shared_ptr<Chromosome>
    invert(std::size_t from, std::size_t to) const override {
        auto genes = genes_;
        std::reverse(genes.begin() + static_cast<std::ptrdiff_t>(from),
                     genes.begin() + static_cast<std::ptrdiff_t>(to) + 1);
        return std::make_shared<BinaryChromosome>(std::move(genes));
    }

    const std::vector<bool>& genes() const { return genes_; }

private:
    std::vector<bool> genes_;
};

// ─── Concrete Unit: OneMax ────────────────────────────────────────────────────

class BitUnit final : public Unit {
public:
    explicit BitUnit(std::shared_ptr<Chromosome> chrom) : chrom_(std::move(chrom)) {}

    double fitness() const override {
        const auto& genes = static_cast<const BinaryChromosome&>(*chrom_).genes();
        int count = 0;
        for (bool b : genes) count += b ? 1 : 0;
        return static_cast<double>(count);
    }

    std::shared_ptr<Chromosome> chromosome() const override { return chrom_; }

    std::shared_ptr<Unit> withChromosome(std::shared_ptr<Chromosome> chrom) const override {
        return std::make_shared<BitUnit>(std::move(chrom));
    }

    std::vector<std::shared_ptr<Unit>> generateUnits(int count) const override {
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

private:
    std::shared_ptr<Chromosome> chrom_;
};

// ─── Main ─────────────────────────────────────────────────────────────────────

int main() {
    BitUnit prototype(std::make_shared<BinaryChromosome>(std::vector<bool>(16, false)));

    auto best = GeneticAlgorithm()
        .withSelection(std::make_shared<TournamentSelection>(0, 3))
        .withCrossover(std::make_shared<SinglePointCrossover>())
        .withMutation(std::make_shared<RandomReplacementMutation>(0.02))
        .withPopulationSize(20)
        .withGenerations(50)
        .run(prototype);

    std::cout << "Best fitness: " << best->fitness() << '\n';
    return 0;
}
