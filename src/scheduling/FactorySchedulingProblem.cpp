#include "scheduling/FactorySchedulingProblem.hpp"
#include "ga_pkg.hpp"
#include "scheduling/ScheduleChromosome.hpp"
#include "scheduling/ScheduleUnit.hpp"
#include <vector>

std::shared_ptr<Unit> FactorySchedulingProblem::createPrototype() const {
    // 初始基因全為 A（實際初始化由 generateUnits 負責隨機排列）
    std::vector<int> base;
    base.reserve(ScheduleChromosome::TOTAL);
    for (int i = 0; i < ScheduleChromosome::COUNT_A; ++i) base.push_back(0);
    for (int i = 0; i < ScheduleChromosome::COUNT_B; ++i) base.push_back(1);
    for (int i = 0; i < ScheduleChromosome::COUNT_C; ++i) base.push_back(2);
    return std::make_shared<ScheduleUnit>(
        std::make_shared<ScheduleChromosome>(std::move(base)));
}

std::shared_ptr<SelectionStrategy> FactorySchedulingProblem::createSelection() const {
    return std::make_shared<RankSelection>();
}

std::shared_ptr<CrossoverStrategy> FactorySchedulingProblem::createCrossover() const {
    return std::make_shared<TwoPointCrossover>();
}

std::shared_ptr<MutationStrategy> FactorySchedulingProblem::createMutation() const {
    return std::make_shared<InversionMutation>();
}
