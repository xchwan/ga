#pragma once
#include <memory>
#include <vector>

#include "ga_pkg/Unit.hpp"
#include "onemax/OneMaxChromosome.hpp"

// OneMax problem: fitness = number of true values in the chromosome; optimal solution is all true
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
