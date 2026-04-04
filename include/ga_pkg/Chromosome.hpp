#pragma once
#include <cstddef>
#include <memory>
#include <vector>

class Chromosome
{
   public:
    virtual ~Chromosome() = default;

    virtual std::size_t size() const = 0;

    // 交配：根據 mask 從兩個親代各取部分基因合成子代
    //   mask[i] = true  → 取 this 的第 i 個基因
    //   mask[i] = false → 取 other 的第 i 個基因
    virtual std::shared_ptr<Chromosome> recombine(const Chromosome& other,
                                                  const std::vector<bool>& mask) const = 0;

    // 變異（隨機替換）：將指定位置的基因做隨機替換，替換成何值由實作自行決定
    virtual std::shared_ptr<Chromosome> mutateAt(const std::vector<std::size_t>& indices) const = 0;

    // 變異（反轉）：將 [from, to] 範圍內的基因序列反轉
    virtual std::shared_ptr<Chromosome> invert(std::size_t from, std::size_t to) const = 0;
};
