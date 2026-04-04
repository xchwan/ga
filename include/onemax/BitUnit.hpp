#pragma once
#include "ga_pkg/Unit.hpp"
#include "onemax/BinaryChromosome.hpp"
#include <memory>
#include <vector>

// OneMax 問題：fitness = chromosome 中 true 的數量，最佳解為全 true
class BitUnit final : public Unit {
public:
    explicit BitUnit(std::shared_ptr<Chromosome> chrom);

    double fitness() const override;
    std::shared_ptr<Chromosome> chromosome() const override;
    std::shared_ptr<Unit> withChromosome(std::shared_ptr<Chromosome> chrom) const override;
    std::vector<std::shared_ptr<Unit>> generateUnits(int count) const override;

private:
    std::shared_ptr<Chromosome> chrom_;
};
