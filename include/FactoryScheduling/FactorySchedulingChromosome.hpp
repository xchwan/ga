#pragma once
#include <vector>

#include "ga_pkg/Chromosome.hpp"

// 工廠排程染色體：600 個任務的序列
// 基因值：0 = 任務 A（1h），1 = 任務 B（2h），2 = 任務 C（3h）
// 固定不變量：恰好 100 個 A、200 個 B、300 個 C
class FactorySchedulingChromosome final : public Chromosome
{
   public:
    explicit FactorySchedulingChromosome(std::vector<int> genes);

    std::size_t size() const override;

    // 交配後修復，確保 A/B/C 數量維持 100/200/300
    std::shared_ptr<Chromosome> recombine(const Chromosome& other,
                                          const std::vector<bool>& mask) const override;

    // 變異：swap 成對的索引位置（保留各任務型別數量）
    std::shared_ptr<Chromosome> mutateAt(const std::vector<std::size_t>& indices) const override;

    // 反轉 [from, to] 區段（保留各任務型別數量）
    std::shared_ptr<Chromosome> invert(std::size_t from, std::size_t to) const override;

    const std::vector<int>& genes() const;

    static constexpr int COUNT_A = 100;
    static constexpr int COUNT_B = 200;
    static constexpr int COUNT_C = 300;
    static constexpr int TOTAL = COUNT_A + COUNT_B + COUNT_C;

   private:
    std::vector<int> genes_;
};
