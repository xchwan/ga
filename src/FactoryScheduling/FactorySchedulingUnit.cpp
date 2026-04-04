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

// Greedy simulation of the schedule
// workers[0][0], workers[0][1]: two workers on machine 0 (handles A, B)
// workers[1][0], workers[1][1]: two workers on machine 1 (handles B, C)
// Each element represents the earliest time the worker can start the next task
double FactorySchedulingUnit::simulate(const std::vector<int>& genes)
{
    // task duration: A=1, B=2, C=3
    const std::array<double, 3> duration = {1.0, 2.0, 3.0};

    // workers[machine][worker] = earliest available time
    std::array<std::array<double, 2>, 2> workers = {{{0.0, 0.0}, {0.0, 0.0}}};

    for (int task : genes)
    {
        if (task == 0)
        {
            // Task A → machine 0 only
            int w = (workers[0][0] <= workers[0][1]) ? 0 : 1;
            workers[0][static_cast<std::size_t>(w)] += duration[0];
        }
        else if (task == 2)
        {
            // Task C → machine 1 only
            int w = (workers[1][0] <= workers[1][1]) ? 0 : 1;
            workers[1][static_cast<std::size_t>(w)] += duration[2];
        }
        else
        {
            // Task B → choose the machine whose earliest available worker is sooner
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

    // Generate the initial gene sequence: 100×A, 200×B, 300×C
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
