#pragma once
#include <cstddef>
#include <memory>
#include <vector>

class Chromosome
{
   public:
    virtual ~Chromosome() = default;

    virtual std::size_t size() const = 0;

    // Recombination: combine genes from two parents according to mask
    //   mask[i] = true  → take gene i from this
    //   mask[i] = false → take gene i from other
    virtual std::shared_ptr<Chromosome> recombine(const Chromosome& other,
                                                  const std::vector<bool>& mask) const = 0;

    // Mutation (random replacement): randomly replace genes at given positions; the replacement value is determined by the implementation
    virtual std::shared_ptr<Chromosome> mutateAt(const std::vector<std::size_t>& indices) const = 0;

    // Mutation (inversion): reverse the gene sequence in the range [from, to]
    virtual std::shared_ptr<Chromosome> invert(std::size_t from, std::size_t to) const = 0;
};
