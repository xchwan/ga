#include "onemax/OneMaxGAProblem.hpp"
#include "scheduling/FactorySchedulingProblem.hpp"
#include "shopping/ShoppingRecommendationProblem.hpp"

int main() {
    OneMaxGAProblem{}.runAndPrint();
    FactorySchedulingProblem{}.runAndPrint();
    ShoppingRecommendationProblem{}.runAndPrint();
    return 0;
}
