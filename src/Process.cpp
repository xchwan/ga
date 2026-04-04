#include "Process.hpp"
#include <algorithm>
#include <numeric>
#include <stdexcept>

Process::Process(ProcessConfig config)
    : config_(std::move(config))
    , rng_(std::random_device{}())
{}

// ─── Public API ───────────────────────────────────────────────────────────────

std::vector<std::shared_ptr<Unit>>
Process::selection(const std::vector<std::shared_ptr<Unit>>& population) const {
    if (population.empty()) return {};

    int n = (config_.selectionSize == 0)
                ? static_cast<int>(population.size() / 2)
                : config_.selectionSize;
    if (n <= 0) return {};

    switch (config_.selectionStrategy) {
        case SelectionStrategy::Tournament: return tournamentSelection(population, n);
        case SelectionStrategy::Rank:       return rankSelection(population, n);
    }
    return {};
}

std::vector<std::shared_ptr<Unit>>
Process::crossover(const std::vector<std::shared_ptr<Unit>>& parents) const {
    if (parents.empty()) return {};

    std::vector<std::shared_ptr<Unit>> offspring;
    offspring.reserve(parents.size());

    for (std::size_t i = 0; i + 1 < parents.size(); i += 2) {
        auto [c1, c2] = [&]() -> std::pair<std::shared_ptr<Unit>, std::shared_ptr<Unit>> {
            switch (config_.crossoverStrategy) {
                case CrossoverStrategy::SinglePoint: return singlePointCrossover(parents[i], parents[i + 1]);
                case CrossoverStrategy::TwoPoint:    return twoPointCrossover(parents[i], parents[i + 1]);
                case CrossoverStrategy::Uniform:     return uniformCrossover(parents[i], parents[i + 1]);
            }
            return {parents[i], parents[i + 1]};
        }();
        offspring.push_back(std::move(c1));
        offspring.push_back(std::move(c2));
    }

    // Odd-sized input: carry the last unpaired parent through unchanged
    if (parents.size() % 2 != 0) offspring.push_back(parents.back());

    return offspring;
}

std::vector<std::shared_ptr<Unit>>
Process::mutation(const std::vector<std::shared_ptr<Unit>>& population) const {
    if (population.empty()) return {};

    std::vector<std::shared_ptr<Unit>> result;
    result.reserve(population.size());

    for (const auto& unit : population) {
        switch (config_.mutationStrategy) {
            case MutationStrategy::RandomReplacement:
                result.push_back(randomReplacementMutation(unit));
                break;
            case MutationStrategy::Inversion:
                result.push_back(inversionMutation(unit));
                break;
        }
    }
    return result;
}

// ─── Selection Helpers ────────────────────────────────────────────────────────

std::vector<std::shared_ptr<Unit>>
Process::tournamentSelection(const std::vector<std::shared_ptr<Unit>>& pop, int n) const {
    int poolSize = std::min(config_.tournamentSize, static_cast<int>(pop.size()));
    std::uniform_int_distribution<int> dist(0, static_cast<int>(pop.size()) - 1);

    std::vector<std::shared_ptr<Unit>> selected;
    selected.reserve(static_cast<std::size_t>(n));

    for (int i = 0; i < n; ++i) {
        std::shared_ptr<Unit> best;
        for (int j = 0; j < poolSize; ++j) {
            const auto& candidate = pop[static_cast<std::size_t>(dist(rng_))];
            if (!best || candidate->fitness() > best->fitness()) best = candidate;
        }
        selected.push_back(best);
    }
    return selected;
}

std::vector<std::shared_ptr<Unit>>
Process::rankSelection(const std::vector<std::shared_ptr<Unit>>& pop, int n) const {
    // Sort indices by fitness descending
    std::vector<int> indices(pop.size());
    std::iota(indices.begin(), indices.end(), 0);
    std::sort(indices.begin(), indices.end(), [&](int a, int b) {
        return pop[static_cast<std::size_t>(a)]->fitness() >
               pop[static_cast<std::size_t>(b)]->fitness();
    });

    // Assign rank weights: best unit gets weight N, worst gets weight 1
    int sz = static_cast<int>(pop.size());
    std::vector<int> weights(static_cast<std::size_t>(sz));
    for (int i = 0; i < sz; ++i) {
        weights[static_cast<std::size_t>(indices[i])] = sz - i;
    }

    std::discrete_distribution<int> dist(weights.begin(), weights.end());

    std::vector<std::shared_ptr<Unit>> selected;
    selected.reserve(static_cast<std::size_t>(n));
    for (int i = 0; i < n; ++i) {
        selected.push_back(pop[static_cast<std::size_t>(dist(rng_))]);
    }
    return selected;
}

// ─── Crossover Helpers ────────────────────────────────────────────────────────

std::pair<std::shared_ptr<Unit>, std::shared_ptr<Unit>>
Process::singlePointCrossover(const std::shared_ptr<Unit>& a,
                               const std::shared_ptr<Unit>& b) const {
    auto genesA = a->chromosome();
    auto genesB = b->chromosome();
    if (genesA.size() != genesB.size())
        throw std::invalid_argument("chromosome length mismatch in crossover");

    std::size_t len = genesA.size();
    if (len < 2) return {a->withChromosome(genesA), b->withChromosome(genesB)};

    std::uniform_int_distribution<std::size_t> dist(1, len - 1);
    std::size_t point = dist(rng_);

    for (std::size_t i = point; i < len; ++i) {
        bool tmp = genesA[i];
        genesA[i] = genesB[i];
        genesB[i] = tmp;
    }

    return {a->withChromosome(std::move(genesA)), b->withChromosome(std::move(genesB))};
}

std::pair<std::shared_ptr<Unit>, std::shared_ptr<Unit>>
Process::twoPointCrossover(const std::shared_ptr<Unit>& a,
                            const std::shared_ptr<Unit>& b) const {
    auto genesA = a->chromosome();
    auto genesB = b->chromosome();
    if (genesA.size() != genesB.size())
        throw std::invalid_argument("chromosome length mismatch in crossover");

    std::size_t len = genesA.size();
    if (len < 2) return {a->withChromosome(genesA), b->withChromosome(genesB)};

    std::uniform_int_distribution<std::size_t> dist(0, len - 1);
    std::size_t p1 = dist(rng_), p2 = dist(rng_);
    if (p1 > p2) std::swap(p1, p2);

    for (std::size_t i = p1; i <= p2; ++i) {
        bool tmp = genesA[i];
        genesA[i] = genesB[i];
        genesB[i] = tmp;
    }

    return {a->withChromosome(std::move(genesA)), b->withChromosome(std::move(genesB))};
}

std::pair<std::shared_ptr<Unit>, std::shared_ptr<Unit>>
Process::uniformCrossover(const std::shared_ptr<Unit>& a,
                           const std::shared_ptr<Unit>& b) const {
    auto genesA = a->chromosome();
    auto genesB = b->chromosome();
    if (genesA.size() != genesB.size())
        throw std::invalid_argument("chromosome length mismatch in crossover");

    std::uniform_int_distribution<int> coin(0, 1);
    for (std::size_t i = 0; i < genesA.size(); ++i) {
        if (coin(rng_)) {
            bool tmp = genesA[i];
            genesA[i] = genesB[i];
            genesB[i] = tmp;
        }
    }

    return {a->withChromosome(std::move(genesA)), b->withChromosome(std::move(genesB))};
}

// ─── Mutation Helpers ─────────────────────────────────────────────────────────

std::shared_ptr<Unit>
Process::randomReplacementMutation(const std::shared_ptr<Unit>& unit) const {
    auto genes = unit->chromosome();
    std::bernoulli_distribution flip(config_.mutationRate);
    for (auto&& gene : genes) {
        if (flip(rng_)) gene = !gene;
    }
    return unit->withChromosome(std::move(genes));
}

std::shared_ptr<Unit>
Process::inversionMutation(const std::shared_ptr<Unit>& unit) const {
    auto genes = unit->chromosome();
    if (genes.size() < 2) return unit->withChromosome(std::move(genes));

    std::uniform_int_distribution<std::size_t> dist(0, genes.size() - 1);
    std::size_t p1 = dist(rng_), p2 = dist(rng_);
    if (p1 > p2) std::swap(p1, p2);

    std::reverse(genes.begin() + static_cast<std::ptrdiff_t>(p1),
                 genes.begin() + static_cast<std::ptrdiff_t>(p2) + 1);

    return unit->withChromosome(std::move(genes));
}
