#include "webShopping/RecommendationUnit.hpp"
#include <random>

RecommendationUnit::RecommendationUnit(std::shared_ptr<Chromosome> chrom,
                                       std::vector<Product>        products,
                                       CustomerProfile             customer,
                                       int                         maxQtyPerProduct)
    : chrom_(std::move(chrom))
    , products_(std::move(products))
    , customer_(std::move(customer))
    , maxQtyPerProduct_(maxQtyPerProduct) {}

std::shared_ptr<Chromosome> RecommendationUnit::chromosome() const { return chrom_; }

const std::vector<Product>& RecommendationUnit::products() const { return products_; }
const CustomerProfile&      RecommendationUnit::customer()  const { return customer_; }

std::shared_ptr<Unit>
RecommendationUnit::withChromosome(std::shared_ptr<Chromosome> chrom) const {
    return std::make_shared<RecommendationUnit>(
        std::move(chrom), products_, customer_, maxQtyPerProduct_);
}

// 適應度：計算偏好加權總分
// 若 Σ(price[i]×qty[i]) > budget 或 Σ(weight[i]×qty[i]) > maxWeight，回傳 0
double RecommendationUnit::fitness() const {
    const auto& qty = static_cast<const QuantityChromosome&>(*chrom_).quantities();

    double totalPrice  = 0.0;
    double totalWeight = 0.0;
    double score       = 0.0;

    for (int i = 0; i < QuantityChromosome::NUM_PRODUCTS; ++i) {
        auto   si  = static_cast<std::size_t>(i);
        double q   = static_cast<double>(qty[si]);
        totalPrice  += q * products_[si].price;
        totalWeight += q * products_[si].weight;
        score       += q * customer_.preference[si];
    }

    if (totalPrice > customer_.budget || totalWeight > customer_.maxWeight) return 0.0;
    return score;
}

std::vector<std::shared_ptr<Unit>> RecommendationUnit::generateUnits(int count) const {
    std::mt19937 rng(std::random_device{}());
    std::uniform_int_distribution<int> dist(0, maxQtyPerProduct_);

    std::vector<std::shared_ptr<Unit>> population;
    population.reserve(static_cast<std::size_t>(count));
    for (int i = 0; i < count; ++i) {
        std::vector<int> quantities(QuantityChromosome::NUM_PRODUCTS);
        for (int& q : quantities) q = dist(rng);
        population.push_back(std::make_shared<RecommendationUnit>(
            std::make_shared<QuantityChromosome>(std::move(quantities), maxQtyPerProduct_),
            products_, customer_, maxQtyPerProduct_));
    }
    return population;
}
