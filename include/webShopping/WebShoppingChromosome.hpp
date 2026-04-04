#pragma once
#include <vector>

#include "ga_pkg/Chromosome.hpp"

// 購物推薦染色體：6 個商品的購買數量
// 每個基因值 ∈ [0, maxQty]，表示對應商品的購買件數
class WebShoppingChromosome final : public Chromosome
{
   public:
    explicit WebShoppingChromosome(std::vector<int> quantities, int maxQty = 5);

    std::size_t size() const override;

    // 交配：依 mask 逐位選取（不需修復，數量合法即可）
    std::shared_ptr<Chromosome> recombine(const Chromosome& other,
                                          const std::vector<bool>& mask) const override;

    // 變異：對每個指定位置的數量做循環遞增 (qty + 1) % (maxQty + 1)
    std::shared_ptr<Chromosome> mutateAt(const std::vector<std::size_t>& indices) const override;

    // 反轉 [from, to] 區段（交換商品順序）
    std::shared_ptr<Chromosome> invert(std::size_t from, std::size_t to) const override;

    const std::vector<int>& quantities() const;

    static constexpr int NUM_PRODUCTS = 6;

   private:
    std::vector<int> quantities_;
    int maxQty_;
};
