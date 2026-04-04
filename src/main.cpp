#include "Process.hpp"
#include "Unit.hpp"
#include <iostream>
#include <memory>
#include <random>
#include <vector>

// ─── Concrete Unit: OneMax ────────────────────────────────────────────────────
// Fitness = number of 'true' bits. Optimal solution is all-true chromosome.

class BitUnit final : public Unit {
public:
    explicit BitUnit(std::vector<bool> genes) : genes_(std::move(genes)) {}

    double fitness() const override {
        int count = 0;
        for (bool b : genes_) count += b ? 1 : 0;
        return static_cast<double>(count);
    }

    std::vector<bool> chromosome() const override { return genes_; }

    std::shared_ptr<Unit> withChromosome(std::vector<bool> genes) const override {
        return std::make_shared<BitUnit>(std::move(genes));
    }

    std::vector<std::shared_ptr<Unit>> generateUnits(int count) const override {
        std::mt19937 rng(std::random_device{}());
        std::bernoulli_distribution coin(0.5);

        std::vector<std::shared_ptr<Unit>> population;
        population.reserve(static_cast<std::size_t>(count));
        for (int i = 0; i < count; ++i) {
            std::vector<bool> genes(genes_.size());
            for (std::size_t j = 0; j < genes_.size(); ++j) genes[j] = coin(rng);
            population.push_back(std::make_shared<BitUnit>(std::move(genes)));
        }
        return population;
    }

private:
    std::vector<bool> genes_;
};

// ─── Main ─────────────────────────────────────────────────────────────────────

int main() {
    constexpr int CHROMOSOME_LEN = 16;
    constexpr int POPULATION     = 20;
    constexpr int GENERATIONS    = 50;

    ProcessConfig cfg;
    cfg.selectionStrategy = SelectionStrategy::Tournament;
    cfg.crossoverStrategy = CrossoverStrategy::SinglePoint;
    cfg.mutationStrategy  = MutationStrategy::RandomReplacement;
    cfg.tournamentSize    = 3;
    cfg.mutationRate      = 0.02;

    Process process(cfg);

    BitUnit prototype(std::vector<bool>(CHROMOSOME_LEN, false));
    auto population = prototype.generateUnits(POPULATION);

    for (int gen = 0; gen < GENERATIONS; ++gen) {
        auto selected  = process.selection(population);
        auto offspring = process.crossover(selected);
        auto mutated   = process.mutation(offspring);

        // Fill population back to original size: keep mutated + elites from previous gen
        population = mutated;
        while (static_cast<int>(population.size()) < POPULATION) {
            population.push_back(prototype.generateUnits(1).front());
        }

        double best = 0.0;
        for (const auto& u : population) best = std::max(best, u->fitness());
        std::cout << "gen " << gen + 1 << " best fitness: " << best << '\n';

        if (best >= CHROMOSOME_LEN) break;
    }

    return 0;
}
