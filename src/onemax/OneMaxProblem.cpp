#include "onemax/OneMaxProblem.hpp"
#include "ga_pkg.hpp"
#include "onemax/OneMaxUnit.hpp"
#include <iostream>
#include <vector>

std::shared_ptr<Unit> OneMaxProblem::createPrototype() const {
    return std::make_shared<OneMaxUnit>(
        std::make_shared<OneMaxChromosome>(
            std::vector<bool>(static_cast<std::size_t>(chromosomeLength), false)));
}

std::shared_ptr<SelectionStrategy> OneMaxProblem::createSelection() const {
    return std::make_shared<TournamentSelection>(tournamentSize);
}

std::shared_ptr<CrossoverStrategy> OneMaxProblem::createCrossover() const {
    return std::make_shared<SinglePointCrossover>();
}

std::shared_ptr<MutationStrategy> OneMaxProblem::createMutation() const {
    return std::make_shared<RandomReplacementMutation>(mutationRate);
}

void OneMaxProblem::describe() const {
    std::cout << "┌─────────────────────────────────────────────────┐\n"
              << "│              OneMax 最大化問題                  │\n"
              << "└─────────────────────────────────────────────────┘\n"
              << "目標：找到一條全為 1 的二進位字串\n"
              << "染色體：長度 " << chromosomeLength << " 的二進位陣列（0 或 1）\n"
              << "適應度：字串中 1 的個數（最佳 = " << chromosomeLength << "）\n"
              << "策略：Tournament Selection(k=" << tournamentSize
              << ") + Single-Point Crossover"
              << " + Random Replacement Mutation(rate=" << mutationRate << ")\n"
              << "族群大小：" << populationSize
              << "，演化代數：" << generations << '\n';
}

void OneMaxProblem::printResult(const Unit& best) const {
    const auto& genes =
        static_cast<const OneMaxChromosome&>(*best.chromosome()).genes();

    std::cout << "── 結果 ──\n最佳染色體：[";
    for (std::size_t i = 0; i < genes.size(); ++i) {
        if (i) std::cout << ',';
        std::cout << (genes[i] ? '1' : '0');
    }
    std::cout << "]\n"
              << "適應度（1 的個數）：" << static_cast<int>(best.fitness())
              << " / " << chromosomeLength << '\n';
}
