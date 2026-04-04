#pragma once
#include <memory>
#include <vector>

#include "ga_pkg/Unit.hpp"
#include "onemax/OneMaxChromosome.hpp"

// OneMax 問題：fitness = chromosome 中 true 的數量，最佳解為全 true
class OneMaxUnit final : public Unit
{
   public:
    explicit OneMaxUnit(std::shared_ptr<Chromosome> chrom);

    double fitness() const override;
    std::shared_ptr<Chromosome> chromosome() const override;
    std::shared_ptr<Unit> withChromosome(std::shared_ptr<Chromosome> chrom) const override;
    std::vector<std::shared_ptr<Unit>> generateUnits(int count) const override;

   private:
    std::shared_ptr<Chromosome> chrom_;
};
