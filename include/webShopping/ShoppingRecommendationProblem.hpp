#pragma once
#include "ga_pkg/GAProblem.hpp"
#include "webShopping/RecommendationUnit.hpp"

// 購物網站推薦 GA 問題
// 策略組合：Tournament Selection + Uniform Crossover + RandomReplacement Mutation
//
// 商品清單（6 項）：
//   0: 筆記型電腦  price=45000, weight=1800g
//   1: 智慧型手機  price=18000, weight=200g
//   2: 無線耳機    price=3500,  weight=250g
//   3: 平板電腦    price=22000, weight=500g
//   4: 數位相機    price=28000, weight=700g
//   5: 智慧手錶    price=7500,  weight=50g
//
// 顧客設定：budget=60000, maxWeight=3000g
// 偏好值：[10, 8, 5, 7, 9, 6]（越高越偏好）
// 每件商品最多購買 3 件
class ShoppingRecommendationProblem : public GAProblem {
public:
    ShoppingRecommendationProblem();

protected:
    std::shared_ptr<Unit>              createPrototype() const override;
    std::shared_ptr<SelectionStrategy> createSelection() const override;
    std::shared_ptr<CrossoverStrategy> createCrossover() const override;
    std::shared_ptr<MutationStrategy>  createMutation()  const override;
    void describe()                      const override;
    void printResult(const Unit& best)   const override;

private:
    std::vector<Product> products_;
    CustomerProfile      customer_;
    int                  maxQtyPerProduct_;
};
