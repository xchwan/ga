#pragma once
#include "ga_pkg/Unit.hpp"
#include "ga_pkg/strategies/crossover/CrossoverStrategy.hpp"
#include "ga_pkg/strategies/mutation/MutationStrategy.hpp"
#include "ga_pkg/strategies/selection/SelectionStrategy.hpp"
#include <memory>

// 純抽象問題定義：只描述「問題是什麼」，完全不依賴 GAfacade
// GAfacade 依賴 GAProblem（而非反過來），呼叫其工廠方法完成組裝與執行
class GAProblem {
public:
    int populationSize = 50;
    int generations    = 100;

    virtual ~GAProblem() = default;

    // 策略工廠（由 GAfacade 呼叫）
    virtual std::shared_ptr<Unit>              createPrototype() const = 0;
    virtual std::shared_ptr<SelectionStrategy> createSelection() const = 0;
    virtual std::shared_ptr<CrossoverStrategy> createCrossover() const = 0;
    virtual std::shared_ptr<MutationStrategy>  createMutation()  const = 0;

    // 問題說明與結果輸出（由 GAfacade::runAndPrint 呼叫）
    virtual void describe()                    const = 0;
    virtual void printResult(const Unit& best) const = 0;
};
