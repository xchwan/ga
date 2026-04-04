#include "FactoryScheduling/FactorySchedulingChromosome.hpp"

#include <algorithm>
#include <array>
#include <cassert>

FactorySchedulingChromosome::FactorySchedulingChromosome(std::vector<int> genes)
    : genes_(std::move(genes))
{
}

std::size_t FactorySchedulingChromosome::size() const
{
    return genes_.size();
}

const std::vector<int>& FactorySchedulingChromosome::genes() const
{
    return genes_;
}

// 交配後修復：
//   1. 依 mask 合成子代
//   2. 計算各型別實際數量 vs 目標 {100, 200, 300}
//   3. 把多餘的型別位置收集起來，填入不足的型別（依序填補）
std::shared_ptr<Chromosome> FactorySchedulingChromosome::recombine(
    const Chromosome& other, const std::vector<bool>& mask) const
{
    const auto& o = static_cast<const FactorySchedulingChromosome&>(other);
    std::vector<int> child(genes_.size());
    for (std::size_t i = 0; i < genes_.size(); ++i) child[i] = mask[i] ? genes_[i] : o.genes_[i];

    // 修復：保持 A=100, B=200, C=300
    const std::array<int, 3> targets = {COUNT_A, COUNT_B, COUNT_C};
    std::array<int, 3> counts = {0, 0, 0};
    for (int g : child) counts[static_cast<std::size_t>(g)]++;

    // 收集「過多」型別的位置
    std::vector<std::size_t> excess_pos;
    excess_pos.reserve(64);
    for (std::size_t i = 0; i < child.size(); ++i)
    {
        int t = child[i];
        if (counts[t] > targets[t])
        {
            counts[t]--;
            excess_pos.push_back(i);
        }
    }

    // 建立需要補入的型別清單
    std::vector<int> needed;
    needed.reserve(excess_pos.size());
    for (int t = 0; t < 3; ++t)
        for (int j = counts[t]; j < targets[t]; ++j) needed.push_back(t);

    // 將缺少的型別填入過多位置
    assert(needed.size() == excess_pos.size());
    for (std::size_t i = 0; i < excess_pos.size(); ++i) child[excess_pos[i]] = needed[i];

    return std::make_shared<FactorySchedulingChromosome>(std::move(child));
}

// 變異：將 indices 兩兩配對，swap 每對的值（保留各型別數量）
// 若 indices 數量為奇數，最後一個忽略
std::shared_ptr<Chromosome> FactorySchedulingChromosome::mutateAt(
    const std::vector<std::size_t>& indices) const
{
    auto newGenes = genes_;
    std::size_t n = indices.size();
    for (std::size_t i = 0; i + 1 < n; i += 2)
    {
        std::swap(newGenes[indices[i]], newGenes[indices[i + 1]]);
    }
    return std::make_shared<FactorySchedulingChromosome>(std::move(newGenes));
}

// 反轉 [from, to] 區段（reordering，不改變各型別總數）
std::shared_ptr<Chromosome> FactorySchedulingChromosome::invert(std::size_t from,
                                                                std::size_t to) const
{
    auto newGenes = genes_;
    std::reverse(newGenes.begin() + static_cast<std::ptrdiff_t>(from),
                 newGenes.begin() + static_cast<std::ptrdiff_t>(to) + 1);
    return std::make_shared<FactorySchedulingChromosome>(std::move(newGenes));
}
