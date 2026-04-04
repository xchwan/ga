#include "webShopping/ShoppingRecommendationProblem.hpp"
#include "ga_pkg.hpp"
#include "webShopping/QuantityChromosome.hpp"
#include <iomanip>
#include <iostream>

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

void ShoppingRecommendationProblem::describe() const {
    std::cout
        << "┌─────────────────────────────────────────────────────────┐\n"
        << "│             購物網站個人化推薦問題                      │\n"
        << "└─────────────────────────────────────────────────────────┘\n"
        << "場景：根據顧客偏好，在預算與承重限制內，最大化購物滿意度\n"
        << '\n'
        << "商品清單（每項最多購買 " << maxQtyPerProduct_ << " 件）：\n"
        << std::left
        << "  " << std::setw(14) << "商品名稱"
        << std::setw(12) << "單價(元)"
        << std::setw(10) << "重量(g)"
        << "偏好值\n"
        << "  " << std::string(46, '-') << '\n';
    for (int i = 0; i < QuantityChromosome::NUM_PRODUCTS; ++i) {
        auto si = static_cast<std::size_t>(i);
        std::cout << "  " << std::setw(14) << products_[si].name
                  << std::setw(12) << products_[si].price
                  << std::setw(10) << products_[si].weight
                  << customer_.preference[si] << '\n';
    }
    std::cout << '\n'
              << "顧客限制：預算 " << customer_.budget << " 元"
              << "，承重上限 " << customer_.maxWeight << " g\n"
              << "染色體：6 個整數，各代表每項商品的購買數量（0~"
              << maxQtyPerProduct_ << "）\n"
              << "適應度：Σ(偏好值 × 數量)；違反預算或承重限制時為 0\n"
              << "變異方式：循環遞增 qty = (qty + 1) % " << (maxQtyPerProduct_ + 1) << '\n'
              << "策略：Tournament Selection(k=3) + Uniform Crossover"
              << " + RandomReplacement Mutation(rate=0.1)\n"
              << "族群大小：" << populationSize << "，演化代數：" << generations << '\n';
}

void ShoppingRecommendationProblem::printResult(const Unit& best) const {
    const auto& qty =
        static_cast<const QuantityChromosome&>(*best.chromosome()).quantities();

    double totalPrice  = 0.0;
    double totalWeight = 0.0;
    for (int i = 0; i < QuantityChromosome::NUM_PRODUCTS; ++i) {
        auto si = static_cast<std::size_t>(i);
        totalPrice  += static_cast<double>(qty[si]) * products_[si].price;
        totalWeight += static_cast<double>(qty[si]) * products_[si].weight;
    }

    std::cout << "── 結果 ──\n"
              << "最高偏好分數：" << best.fitness() << '\n'
              << '\n'
              << "推薦購物清單：\n"
              << std::left
              << "  " << std::setw(14) << "商品名稱"
              << std::setw(6)  << "數量"
              << std::setw(14) << "小計(元)"
              << "小計重量(g)\n"
              << "  " << std::string(46, '-') << '\n';

    for (int i = 0; i < QuantityChromosome::NUM_PRODUCTS; ++i) {
        auto si = static_cast<std::size_t>(i);
        if (qty[si] == 0) continue;
        std::cout << "  " << std::setw(14) << products_[si].name
                  << std::setw(6)  << qty[si]
                  << std::setw(14) << (qty[si] * products_[si].price)
                  << (qty[si] * products_[si].weight) << '\n';
    }

    std::cout << "  " << std::string(46, '-') << '\n'
              << "  " << std::setw(20) << "合計"
              << std::setw(14) << totalPrice << totalWeight << " g\n"
              << '\n'
              << "預算使用率：" << std::fixed << std::setprecision(1)
              << (totalPrice / customer_.budget * 100.0) << "%"
              << "（" << totalPrice << " / " << customer_.budget << " 元）\n"
              << "重量使用率："
              << (totalWeight / customer_.maxWeight * 100.0) << "%"
              << "（" << totalWeight << " / " << customer_.maxWeight << " g）\n"
              << std::defaultfloat;
}
