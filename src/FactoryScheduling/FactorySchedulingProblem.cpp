#include "FactoryScheduling/FactorySchedulingProblem.hpp"

#include <array>
#include <iostream>
#include <vector>

#include "FactoryScheduling/FactorySchedulingChromosome.hpp"
#include "FactoryScheduling/FactorySchedulingUnit.hpp"
#include "ga_pkg.hpp"

std::shared_ptr<Unit> FactorySchedulingProblem::createPrototype() const
{
    // 初始基因全為 A（實際初始化由 generateUnits 負責隨機排列）
    std::vector<int> base;
    base.reserve(FactorySchedulingChromosome::TOTAL);
    for (int i = 0; i < FactorySchedulingChromosome::COUNT_A; ++i) base.push_back(0);
    for (int i = 0; i < FactorySchedulingChromosome::COUNT_B; ++i) base.push_back(1);
    for (int i = 0; i < FactorySchedulingChromosome::COUNT_C; ++i) base.push_back(2);
    return std::make_shared<FactorySchedulingUnit>(
        std::make_shared<FactorySchedulingChromosome>(std::move(base)));
}

std::shared_ptr<SelectionStrategy> FactorySchedulingProblem::createSelection() const
{
    return std::make_shared<RankSelection>();
}

std::shared_ptr<CrossoverStrategy> FactorySchedulingProblem::createCrossover() const
{
    return std::make_shared<TwoPointCrossover>();
}

std::shared_ptr<MutationStrategy> FactorySchedulingProblem::createMutation() const
{
    return std::make_shared<InversionMutation>();
}

void FactorySchedulingProblem::describe() const
{
    std::cout << "┌─────────────────────────────────────────────────────────┐\n"
              << "│             工廠生產排程最佳化問題                      │\n"
              << "└─────────────────────────────────────────────────────────┘\n"
              << "場景：工廠需完成 " << FactorySchedulingChromosome::TOTAL
              << " 項任務，目標最小化完工時間（Makespan）\n"
              << '\n'
              << "任務類型：\n"
              << "  A：" << FactorySchedulingChromosome::COUNT_A
              << " 件，每件耗時 1 小時，只能在機器 0 執行\n"
              << "  B：" << FactorySchedulingChromosome::COUNT_B
              << " 件，每件耗時 2 小時，機器 0 或 1 皆可執行\n"
              << "  C：" << FactorySchedulingChromosome::COUNT_C
              << " 件，每件耗時 3 小時，只能在機器 1 執行\n"
              << '\n'
              << "機器配置：\n"
              << "  機器 0（可執行 A、B）：2 名工人\n"
              << "  機器 1（可執行 B、C）：2 名工人\n"
              << "  同機器工人各自獨立，一次承接一項任務\n"
              << '\n'
              << "染色體：600 個任務的執行順序（排列編碼，保證 A/B/C 數量不變）\n"
              << "適應度：−Makespan（越大越好，即完工時間越短）\n"
              << "策略：Rank Selection + Two-Point Crossover + Inversion Mutation\n"
              << "      ↑ 交配後自動修復，確保 A/B/C 數量維持 100/200/300\n"
              << "族群大小：" << populationSize << "，演化代數：" << generations << '\n';
}

void FactorySchedulingProblem::printResult(const Unit& best) const
{
    double makespan = -best.fitness();

    // 統計最佳解中各任務指派機器的分布
    const auto& genes = static_cast<const FactorySchedulingChromosome&>(*best.chromosome()).genes();
    int bOnM0 = 0, bOnM1 = 0;
    // 重新模擬以取得 B 任務分配（簡易統計：B 優先分給負載較低的機器）
    std::array<double, 2> machineLoad = {0.0, 0.0};
    for (int task : genes)
    {
        if (task == 0)
        {
            machineLoad[0] += 1.0;
        }
        else if (task == 2)
        {
            machineLoad[1] += 3.0;
        }
        else
        {
            if (machineLoad[0] <= machineLoad[1])
            {
                machineLoad[0] += 2.0;
                ++bOnM0;
            }
            else
            {
                machineLoad[1] += 2.0;
                ++bOnM1;
            }
        }
    }

    std::cout << "── 結果 ──\n"
              << "最佳 Makespan：" << makespan << " 小時\n"
              << '\n'
              << "任務分配概況：\n"
              << "  機器 0：A×" << FactorySchedulingChromosome::COUNT_A << " + B×" << bOnM0
              << "  → 總工作量 " << (FactorySchedulingChromosome::COUNT_A * 1 + bOnM0 * 2)
              << " 小時\n"
              << "  機器 1：B×" << bOnM1 << " + C×" << FactorySchedulingChromosome::COUNT_C
              << "  → 總工作量 " << (bOnM1 * 2 + FactorySchedulingChromosome::COUNT_C * 3)
              << " 小時\n"
              << '\n'
              << "理論下界：max(機器0總量÷2工人, 機器1總量÷2工人)\n"
              << "         ≥ " << (FactorySchedulingChromosome::COUNT_C * 3) / 2
              << " 小時（光是 C 任務就需 " << FactorySchedulingChromosome::COUNT_C * 3
              << "h ÷ 2 人）\n";
}
