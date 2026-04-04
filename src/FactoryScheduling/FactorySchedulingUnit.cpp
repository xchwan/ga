#include "FactoryScheduling/FactorySchedulingUnit.hpp"

#include <algorithm>
#include <array>
#include <numeric>
#include <random>

FactorySchedulingUnit::FactorySchedulingUnit(std::shared_ptr<Chromosome> chrom)
    : chrom_(std::move(chrom))
{
}

std::shared_ptr<Chromosome> FactorySchedulingUnit::chromosome() const
{
    return chrom_;
}

std::shared_ptr<Unit> FactorySchedulingUnit::withChromosome(std::shared_ptr<Chromosome> chrom) const
{
    return std::make_shared<FactorySchedulingUnit>(std::move(chrom));
}

// 貪心模擬排程
// workers[0][0], workers[0][1]：機器 0 的兩名工人（可處理 A, B）
// workers[1][0], workers[1][1]：機器 1 的兩名工人（可處理 B, C）
// 每個元素代表該工人下次可開始工作的時間
double FactorySchedulingUnit::simulate(const std::vector<int>& genes)
{
    // task duration: A=1, B=2, C=3
    const std::array<double, 3> duration = {1.0, 2.0, 3.0};

    // workers[machine][worker] = 可用時間
    std::array<std::array<double, 2>, 2> workers = {{{0.0, 0.0}, {0.0, 0.0}}};

    for (int task : genes)
    {
        if (task == 0)
        {
            // 任務 A → 只能用機器 0
            int w = (workers[0][0] <= workers[0][1]) ? 0 : 1;
            workers[0][static_cast<std::size_t>(w)] += duration[0];
        }
        else if (task == 2)
        {
            // 任務 C → 只能用機器 1
            int w = (workers[1][0] <= workers[1][1]) ? 0 : 1;
            workers[1][static_cast<std::size_t>(w)] += duration[2];
        }
        else
        {
            // 任務 B → 選兩台機器中最早可用工人所在的那台
            double best0 = std::min(workers[0][0], workers[0][1]);
            double best1 = std::min(workers[1][0], workers[1][1]);
            int machine = (best0 <= best1) ? 0 : 1;
            int w = (workers[static_cast<std::size_t>(machine)][0] <=
                     workers[static_cast<std::size_t>(machine)][1])
                        ? 0
                        : 1;
            workers[static_cast<std::size_t>(machine)][static_cast<std::size_t>(w)] += duration[1];
        }
    }

    double makespan = 0.0;
    for (const auto& m : workers)
        makespan = std::accumulate(m.begin(), m.end(), makespan,
                                   [](double acc, double t) { return std::max(acc, t); });
    return makespan;
}

double FactorySchedulingUnit::fitness() const
{
    const auto& genes = static_cast<const FactorySchedulingChromosome&>(*chrom_).genes();
    return -simulate(genes);
}

std::vector<std::shared_ptr<Unit>> FactorySchedulingUnit::generateUnits(int count) const
{
    std::mt19937 rng(std::random_device{}());

    // 產生初始基因序列：100×A, 200×B, 300×C
    std::vector<int> base;
    base.reserve(FactorySchedulingChromosome::TOTAL);
    for (int i = 0; i < FactorySchedulingChromosome::COUNT_A; ++i) base.push_back(0);
    for (int i = 0; i < FactorySchedulingChromosome::COUNT_B; ++i) base.push_back(1);
    for (int i = 0; i < FactorySchedulingChromosome::COUNT_C; ++i) base.push_back(2);

    std::vector<std::shared_ptr<Unit>> population;
    population.reserve(static_cast<std::size_t>(count));
    for (int i = 0; i < count; ++i)
    {
        std::shuffle(base.begin(), base.end(), rng);
        population.push_back(std::make_shared<FactorySchedulingUnit>(
            std::make_shared<FactorySchedulingChromosome>(base)));
    }
    return population;
}
