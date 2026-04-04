#include "webShopping/WebShoppingUnit.hpp"
#include <random>

WebShoppingUnit::WebShoppingUnit(std::shared_ptr<Chromosome> chrom,
                                       std::vector<Product>        products,
                                       CustomerProfile             customer,
                                       int                         maxQtyPerProduct)
    : chrom_(std::move(chrom))
    , products_(std::move(products))
    , customer_(std::move(customer))
    , maxQtyPerProduct_(maxQtyPerProduct) {}

std::shared_ptr<Chromosome> WebShoppingUnit::chromosome() const { return chrom_; }

const std::vector<Product>& WebShoppingUnit::products() const { return products_; }
const CustomerProfile&      WebShoppingUnit::customer()  const { return customer_; }

std::shared_ptr<Unit>
WebShoppingUnit::withChromosome(std::shared_ptr<Chromosome> chrom) const {
    return std::make_shared<WebShoppingUnit>(
        std::move(chrom), products_, customer_, maxQtyPerProduct_);
}

// 適應度：計算偏好加權總分
// 若 Σ(price[i]×qty[i]) > budget 或 Σ(weight[i]×qty[i]) > maxWeight，回傳 0
double WebShoppingUnit::fitness() const {
    const auto& qty = static_cast<const WebShoppingChromosome&>(*chrom_).quantities();

    double totalPrice  = 0.0;
    double totalWeight = 0.0;
    double score       = 0.0;

    for (int i = 0; i < WebShoppingChromosome::NUM_PRODUCTS; ++i) {
        auto   si  = static_cast<std::size_t>(i);
        double q   = static_cast<double>(qty[si]);
        totalPrice  += q * products_[si].price;
        totalWeight += q * products_[si].weight;
        score       += q * customer_.preference[si];
    }

    if (totalPrice > customer_.budget || totalWeight > customer_.maxWeight) return 0.0;
    return score;
}

std::vector<std::shared_ptr<Unit>> WebShoppingUnit::generateUnits(int count) const {
    std::mt19937 rng(std::random_device{}());
    std::uniform_int_distribution<int> dist(0, maxQtyPerProduct_);

    std::vector<std::shared_ptr<Unit>> population;
    population.reserve(static_cast<std::size_t>(count));
    for (int i = 0; i < count; ++i) {
        std::vector<int> quantities(WebShoppingChromosome::NUM_PRODUCTS);
        for (int& q : quantities) q = dist(rng);
        population.push_back(std::make_shared<WebShoppingUnit>(
            std::make_shared<WebShoppingChromosome>(std::move(quantities), maxQtyPerProduct_),
            products_, customer_, maxQtyPerProduct_));
    }
    return population;
}
