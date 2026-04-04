#pragma once
#include <algorithm>
#include <memory>
#include <vector>

#include "ga_pkg/Chromosome.hpp"

class OneMaxChromosome final : public Chromosome
{
   public:
    explicit OneMaxChromosome(std::vector<bool> genes);

    std::size_t size() const override;

    std::shared_ptr<Chromosome> recombine(const Chromosome& other,
                                          const std::vector<bool>& mask) const override;

    std::shared_ptr<Chromosome> mutateAt(const std::vector<std::size_t>& indices) const override;

    std::shared_ptr<Chromosome> invert(std::size_t from, std::size_t to) const override;

    const std::vector<bool>& genes() const;

   private:
    std::vector<bool> genes_;
};
