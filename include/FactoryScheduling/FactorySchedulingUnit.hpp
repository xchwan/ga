#pragma once
#include <memory>
#include <vector>

#include "FactoryScheduling/FactorySchedulingChromosome.hpp"
#include "ga_pkg/Unit.hpp"

// 工廠排程個體
// 適應度 = -makespan（makespan 越小越好，取負值讓 GA 最大化）
//
// 模擬規則：
//   機器 0：可執行 A（1h）和 B（2h），有 2 名工人
//   機器 1：可執行 B（2h）和 C（3h），有 2 名工人
//   任務 B 可由兩台機器處理，指派給「最早可用工人時間較小」的那台機器
//   同一機器的工人依序承接任務，選擇當前結束時間最早的工人
class FactorySchedulingUnit final : public Unit
{
   public:
    explicit FactorySchedulingUnit(std::shared_ptr<Chromosome> chrom);

    double fitness() const override;
    std::shared_ptr<Chromosome> chromosome() const override;
    std::shared_ptr<Unit> withChromosome(std::shared_ptr<Chromosome> chrom) const override;
    std::vector<std::shared_ptr<Unit>> generateUnits(int count) const override;

   private:
    std::shared_ptr<Chromosome> chrom_;

    // 模擬排程，返回 makespan
    static double simulate(const std::vector<int>& genes);
};
