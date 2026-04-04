#pragma once
#include "ga_pkg/Unit.hpp"
#include "webShopping/QuantityChromosome.hpp"
#include <array>
#include <memory>
#include <string>
#include <vector>

// 商品資料
struct Product {
    std::string name;
    double      price;   // 元
    double      weight;  // 公克
};

// 顧客設定：預算、重量限制、對各商品的偏好值
struct CustomerProfile {
    double              budget;
    double              maxWeight;
    std::array<double, QuantityChromosome::NUM_PRODUCTS> preference;
};

// 購物推薦個體
// 適應度 = Σ(preference[i] × quantity[i])，若違反預算或重量限制則為 0
class RecommendationUnit final : public Unit {
public:
    RecommendationUnit(std::shared_ptr<Chromosome>     chrom,
                       std::vector<Product>            products,
                       CustomerProfile                 customer,
                       int                             maxQtyPerProduct = 5);

    double fitness() const override;
    std::shared_ptr<Chromosome> chromosome() const override;
    std::shared_ptr<Unit> withChromosome(std::shared_ptr<Chromosome> chrom) const override;
    std::vector<std::shared_ptr<Unit>> generateUnits(int count) const override;

    const std::vector<Product>& products() const;
    const CustomerProfile&      customer()  const;

private:
    std::shared_ptr<Chromosome> chrom_;
    std::vector<Product>        products_;
    CustomerProfile             customer_;
    int                         maxQtyPerProduct_;
};
