#include "ga_pkg/GAfacade.hpp"
#include "onemax/OneMaxGAProblem.hpp"
#include "FactoryScheduling/FactorySchedulingProblem.hpp"
#include "webShopping/ShoppingRecommendationProblem.hpp"

int main() {
    GAfacade::runAndPrint(OneMaxGAProblem{});
    GAfacade::runAndPrint(FactorySchedulingProblem{});
    GAfacade::runAndPrint(ShoppingRecommendationProblem{});
    return 0;
}
