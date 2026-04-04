#include "webShopping/WebShoppingProblem.hpp"

#include <iomanip>
#include <iostream>

#include "ga_pkg.hpp"
#include "webShopping/WebShoppingChromosome.hpp"

WebShoppingProblem::WebShoppingProblem()
    : products_({
          {"Laptop", 45000.0, 1800.0},           {"Smartphone", 18000.0, 200.0},
          {"Wireless Earphones", 3500.0, 250.0}, {"Tablet", 22000.0, 500.0},
          {"Digital Camera", 28000.0, 700.0},    {"Smartwatch", 7500.0, 50.0},
      }),
      customer_({60000.0, 3000.0, {10.0, 8.0, 5.0, 7.0, 9.0, 6.0}}),
      maxQtyPerProduct_(3)
{
    populationSize = 80;
    generations    = 150;
}

std::shared_ptr<Unit> WebShoppingProblem::createPrototype() const
{
    std::vector<int> initQty(WebShoppingChromosome::NUM_PRODUCTS, 0);
    return std::make_shared<WebShoppingUnit>(
        std::make_shared<WebShoppingChromosome>(std::move(initQty), maxQtyPerProduct_), products_,
        customer_, maxQtyPerProduct_);
}

std::shared_ptr<SelectionStrategy> WebShoppingProblem::createSelection() const
{
    return std::make_shared<TournamentSelection>(3);
}

std::shared_ptr<CrossoverStrategy> WebShoppingProblem::createCrossover() const
{
    return std::make_shared<UniformCrossover>();
}

std::shared_ptr<MutationStrategy> WebShoppingProblem::createMutation() const
{
    return std::make_shared<RandomReplacementMutation>(0.1);
}

void WebShoppingProblem::describe() const
{
    std::cout << "┌─────────────────────────────────────────────────────────┐\n"
              << "│         Personalized Shopping Recommendation Problem    │\n"
              << "└─────────────────────────────────────────────────────────┘\n"
              << "Scenario: maximize shopping satisfaction within budget and weight limit based on customer preferences\n"
              << '\n'
              << "Product list (max " << maxQtyPerProduct_ << " units per product):\n"
              << std::left << "  " << std::setw(22) << "Product name" << std::setw(12) << "Unit price"
              << std::setw(10) << "Weight(g)" << "Preference\n"
              << "  " << std::string(54, '-') << '\n';
    for (int i = 0; i < WebShoppingChromosome::NUM_PRODUCTS; ++i)
    {
        auto si = static_cast<std::size_t>(i);
        std::cout << "  " << std::setw(14) << products_[si].name << std::setw(12)
                  << products_[si].price << std::setw(10) << products_[si].weight
                  << customer_.preference[si] << '\n';
    }
    std::cout << '\n'
              << "Customer constraints: Budget " << customer_.budget << ", Weight limit "
              << customer_.maxWeight << " g\n"
              << "Chromosome: 6 integers, each representing the purchase quantity per product (0~" << maxQtyPerProduct_ << ")\n"
              << "Fitness: Σ(preference × qty); 0 if budget or weight limit is violated\n"
              << "Mutation: cyclic increment qty = (qty + 1) % " << (maxQtyPerProduct_ + 1) << '\n'
              << "Strategy: Tournament Selection(k=3) + Uniform Crossover"
              << " + RandomReplacement Mutation(rate=0.1)\n"
              << "Population size: " << populationSize << ", Generations: " << generations << '\n';
}

void WebShoppingProblem::printResult(const Unit& best) const
{
    const auto& qty = static_cast<const WebShoppingChromosome&>(*best.chromosome()).quantities();

    double totalPrice = 0.0;
    double totalWeight = 0.0;
    for (int i = 0; i < WebShoppingChromosome::NUM_PRODUCTS; ++i)
    {
        auto si = static_cast<std::size_t>(i);
        totalPrice += static_cast<double>(qty[si]) * products_[si].price;
        totalWeight += static_cast<double>(qty[si]) * products_[si].weight;
    }

    std::cout << "── Result ──\n"
              << "Highest preference score: " << best.fitness() << '\n'
              << '\n'
              << "Recommendation list:\n"
              << std::left << "  " << std::setw(22) << "Product name" << std::setw(6) << "Qty"
              << std::setw(14) << "Subtotal" << "Subtotal weight(g)\n"
              << "  " << std::string(54, '-') << '\n';

    for (int i = 0; i < WebShoppingChromosome::NUM_PRODUCTS; ++i)
    {
        auto si = static_cast<std::size_t>(i);
        if (qty[si] == 0) continue;
        std::cout << "  " << std::setw(22) << products_[si].name << std::setw(6) << qty[si]
                  << std::setw(14) << (qty[si] * products_[si].price)
                  << (qty[si] * products_[si].weight) << '\n';
    }

    std::cout << "  " << std::string(54, '-') << '\n'
              << "  " << std::setw(28) << "Total" << std::setw(14) << totalPrice << totalWeight
              << " g\n"
              << '\n'
              << "Budget usage: " << std::fixed << std::setprecision(1)
              << (totalPrice / customer_.budget * 100.0) << "%" << " (" << totalPrice << " / "
              << customer_.budget << ")\n"
              << "Weight usage: " << (totalWeight / customer_.maxWeight * 100.0) << "%" << " ("
              << totalWeight << " / " << customer_.maxWeight << " g)\n"
              << std::defaultfloat;
}
