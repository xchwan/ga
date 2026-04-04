#include "onemax/OneMaxGAProblem.hpp"
#include "FactoryScheduling/FactorySchedulingProblem.hpp"
#include "webShopping/ShoppingRecommendationProblem.hpp"

int main() {
    OneMaxGAProblem{}.runAndPrint();
    FactorySchedulingProblem{}.runAndPrint();
    ShoppingRecommendationProblem{}.runAndPrint();
    return 0;
}
