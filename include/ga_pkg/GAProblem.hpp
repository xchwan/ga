#pragma once
#include "ga_pkg/Unit.hpp"
#include "ga_pkg/strategies/crossover/CrossoverStrategy.hpp"
#include "ga_pkg/strategies/mutation/MutationStrategy.hpp"
#include "ga_pkg/strategies/selection/SelectionStrategy.hpp"
#include <memory>

class GAProblem {
public:
    int populationSize = 50;
    int generations    = 100;

    virtual ~GAProblem() = default;

    // 執行 GA 並回傳最佳個體
    std::shared_ptr<Unit> run() const;

    // Template Method：印出問題說明 → 執行 GA → 印出結果
    void runAndPrint() const;

protected:
    virtual std::shared_ptr<Unit>              createPrototype()  const = 0;
    virtual std::shared_ptr<SelectionStrategy> createSelection()  const = 0;
    virtual std::shared_ptr<CrossoverStrategy> createCrossover()  const = 0;
    virtual std::shared_ptr<MutationStrategy>  createMutation()   const = 0;

    // 印出問題背景與設定說明
    virtual void describe()                      const = 0;

    // 印出 GA 最佳解的詳細結果
    virtual void printResult(const Unit& best)   const = 0;
};
