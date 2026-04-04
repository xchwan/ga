#pragma once
#include <array>
#include <memory>
#include <string>
#include <vector>

#include "ga_pkg/Unit.hpp"
#include "webShopping/WebShoppingChromosome.hpp"

// Product data
struct Product
{
    std::string name;
    double price;   // NTD
    double weight;  // grams
};

// Customer settings: budget, weight limit, and preference values for each product
struct CustomerProfile
{
    double budget;
    double maxWeight;
    std::array<double, WebShoppingChromosome::NUM_PRODUCTS> preference;
};

// Shopping recommendation individual
// Fitness = Σ(preference[i] × quantity[i]); returns 0 if budget or weight constraint is violated
class WebShoppingUnit final : public Unit
{
   public:
    WebShoppingUnit(std::shared_ptr<Chromosome> chrom, std::vector<Product> products,
                    CustomerProfile customer, int maxQtyPerProduct = 5);

    double fitness() const override;
    std::shared_ptr<Chromosome> chromosome() const override;
    std::shared_ptr<Unit> withChromosome(std::shared_ptr<Chromosome> chrom) const override;
    std::vector<std::shared_ptr<Unit>> generateUnits(int count) const override;

   private:
    std::shared_ptr<Chromosome> chrom_;
    std::vector<Product> products_;
    CustomerProfile customer_;
    int maxQtyPerProduct_;
};
