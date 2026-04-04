#pragma once
#include <vector>

#include "ga_pkg/Chromosome.hpp"

// Factory scheduling chromosome: a sequence of 600 tasks
// Gene values: 0 = task A (1h), 1 = task B (2h), 2 = task C (3h)
// Fixed invariant: exactly 100 A, 200 B, and 300 C tasks
class FactorySchedulingChromosome final : public Chromosome
{
   public:
    explicit FactorySchedulingChromosome(std::vector<int> genes);

    std::size_t size() const override;

    // Recombine with repair to ensure A/B/C counts remain 100/200/300
    std::shared_ptr<Chromosome> recombine(const Chromosome& other,
                                          const std::vector<bool>& mask) const override;

    // Mutation: swap pairs of index positions (preserves per-task-type counts)
    std::shared_ptr<Chromosome> mutateAt(const std::vector<std::size_t>& indices) const override;

    // Invert the [from, to] segment (preserves per-task-type counts)
    std::shared_ptr<Chromosome> invert(std::size_t from, std::size_t to) const override;

    const std::vector<int>& genes() const;

    static constexpr int COUNT_A = 100;
    static constexpr int COUNT_B = 200;
    static constexpr int COUNT_C = 300;
    static constexpr int TOTAL = COUNT_A + COUNT_B + COUNT_C;

   private:
    std::vector<int> genes_;
};
