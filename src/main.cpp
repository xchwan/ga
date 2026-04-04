#include "ga_pkg/GAfacade.hpp"
#include "onemax/OneMaxProblem.hpp"
#include "FactoryScheduling/FactorySchedulingProblem.hpp"
#include "webShopping/WebShoppingProblem.hpp"

int main() {
    GAfacade::runAndPrint(OneMaxProblem{});
    GAfacade::runAndPrint(FactorySchedulingProblem{});
    GAfacade::runAndPrint(WebShoppingProblem{});
    return 0;
}
