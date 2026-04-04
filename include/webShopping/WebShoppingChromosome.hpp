#pragma once
#include <vector>

#include "ga_pkg/Chromosome.hpp"

// Shopping recommendation chromosome: purchase quantities for 6 products
// Each gene value is in [0, maxQty], representing the number of units to buy for the corresponding product
class WebShoppingChromosome final : public Chromosome
{
   public:
    explicit WebShoppingChromosome(std::vector<int> quantities, int maxQty = 5);

    std::size_t size() const override;

    // Recombination: select gene-by-gene according to mask (no repair needed; quantities are always valid)
    std::shared_ptr<Chromosome> recombine(const Chromosome& other,
                                          const std::vector<bool>& mask) const override;

    // Mutation: cyclically increment each specified position's quantity: (qty + 1) % (maxQty + 1)
    std::shared_ptr<Chromosome> mutateAt(const std::vector<std::size_t>& indices) const override;

    // Invert the [from, to] segment (swap product order)
    std::shared_ptr<Chromosome> invert(std::size_t from, std::size_t to) const override;

    const std::vector<int>& quantities() const;

    static constexpr int NUM_PRODUCTS = 6;

   private:
    std::vector<int> quantities_;
    int maxQty_;
};
