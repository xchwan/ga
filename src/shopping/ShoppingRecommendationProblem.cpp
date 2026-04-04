#include "shopping/ShoppingRecommendationProblem.hpp"
#include "ga_pkg.hpp"
#include "shopping/QuantityChromosome.hpp"

ShoppingRecommendationProblem::ShoppingRecommendationProblem()
    : maxQtyPerProduct_(3) {
    populationSize = 80;
    generations    = 150;

    products_ = {
        {"筆記型電腦", 45000.0, 1800.0},
        {"智慧型手機", 18000.0,  200.0},
        {"無線耳機",    3500.0,  250.0},
        {"平板電腦",   22000.0,  500.0},
        {"數位相機",   28000.0,  700.0},
        {"智慧手錶",    7500.0,   50.0},
    };

    customer_ = {
        60000.0,   // budget
        3000.0,    // maxWeight (g)
        {10.0, 8.0, 5.0, 7.0, 9.0, 6.0}  // preference
    };
}

std::shared_ptr<Unit> ShoppingRecommendationProblem::createPrototype() const {
    std::vector<int> initQty(QuantityChromosome::NUM_PRODUCTS, 0);
    return std::make_shared<RecommendationUnit>(
        std::make_shared<QuantityChromosome>(std::move(initQty), maxQtyPerProduct_),
        products_, customer_, maxQtyPerProduct_);
}

std::shared_ptr<SelectionStrategy> ShoppingRecommendationProblem::createSelection() const {
    return std::make_shared<TournamentSelection>(3);
}

std::shared_ptr<CrossoverStrategy> ShoppingRecommendationProblem::createCrossover() const {
    return std::make_shared<UniformCrossover>();
}

std::shared_ptr<MutationStrategy> ShoppingRecommendationProblem::createMutation() const {
    return std::make_shared<RandomReplacementMutation>(0.1);
}
