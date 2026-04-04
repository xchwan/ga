#pragma once
#include "ga_pkg/Problem.hpp"
#include "webShopping/WebShoppingUnit.hpp"

// Web shopping recommendation GA problem
// Strategy combination: Tournament Selection + Uniform Crossover + RandomReplacement Mutation
//
// Product list (6 items):
//   0: Laptop          price=45000, weight=1800g
//   1: Smartphone      price=18000, weight=200g
//   2: Wireless Earbuds price=3500,  weight=250g
//   3: Tablet          price=22000, weight=500g
//   4: Digital Camera  price=28000, weight=700g
//   5: Smartwatch      price=7500,  weight=50g
//
// Customer settings: budget=60000, maxWeight=3000g
// Preference values: [10, 8, 5, 7, 9, 6] (higher = more preferred)
// Maximum 3 units per product
class WebShoppingProblem : public Problem
{
   public:
    WebShoppingProblem();

   public:
    std::shared_ptr<Unit> createPrototype() const override;
    std::shared_ptr<SelectionStrategy> createSelection() const override;
    std::shared_ptr<CrossoverStrategy> createCrossover() const override;
    std::shared_ptr<MutationStrategy> createMutation() const override;
    void describe() const override;
    void printResult(const Unit& best) const override;

   private:
    std::vector<Product> products_;
    CustomerProfile customer_;
    int maxQtyPerProduct_;
};
