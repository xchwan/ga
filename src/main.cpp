#include "onemax/OneMaxGAProblem.hpp"
#include "scheduling/FactorySchedulingProblem.hpp"
#include "scheduling/ScheduleChromosome.hpp"
#include "shopping/RecommendationUnit.hpp"
#include "shopping/ShoppingRecommendationProblem.hpp"
#include "shopping/QuantityChromosome.hpp"
#include <iostream>

// ── OneMax ──────────────────────────────────────────────────────────────────
static void runOneMax() {
    std::cout << "=== OneMax ===\n";
    auto best = OneMaxGAProblem{}.run();
    std::cout << "Best fitness (# of 1s): " << best->fitness() << " / 16\n\n";
}

// ── 工廠生產排程 ─────────────────────────────────────────────────────────────
static void runFactoryScheduling() {
    std::cout << "=== 工廠生產排程 (Factory Scheduling) ===\n";
    std::cout << "策略：Rank Selection + Two-Point Crossover + Inversion Mutation\n";
    auto best = FactorySchedulingProblem{}.run();
    double makespan = -best->fitness();
    std::cout << "Best makespan: " << makespan << " 小時\n\n";
}

// ── 購物網站推薦 ─────────────────────────────────────────────────────────────
static void runShoppingRecommendation() {
    std::cout << "=== 購物網站推薦 (Shopping Recommendation) ===\n";
    std::cout << "策略：Tournament Selection + Uniform Crossover + RandomReplacement Mutation\n";

    ShoppingRecommendationProblem problem;
    auto best = problem.run();
    std::cout << "Best preference score: " << best->fitness() << '\n';

    // 印出具體推薦數量
    const auto& qty = static_cast<const QuantityChromosome&>(*best->chromosome()).quantities();
    const auto& rec = static_cast<const RecommendationUnit&>(*best);
    const auto& products = rec.products();
    const auto& customer = rec.customer();

    double totalPrice  = 0.0;
    double totalWeight = 0.0;
    std::cout << "推薦清單：\n";
    for (int i = 0; i < QuantityChromosome::NUM_PRODUCTS; ++i) {
        auto   si = static_cast<std::size_t>(i);
        if (qty[si] > 0) {
            std::cout << "  " << products[si].name
                      << " × " << qty[si]
                      << "  (單價 " << products[si].price << " 元"
                      << "，" << products[si].weight << " g)\n";
        }
        totalPrice  += static_cast<double>(qty[si]) * products[si].price;
        totalWeight += static_cast<double>(qty[si]) * products[si].weight;
    }
    std::cout << "總花費：" << totalPrice  << " 元 (預算 " << customer.budget    << " 元)\n";
    std::cout << "總重量：" << totalWeight << " g  (限重 " << customer.maxWeight << " g)\n\n";
}

int main() {
    runOneMax();
    runFactoryScheduling();
    runShoppingRecommendation();
    return 0;
}
