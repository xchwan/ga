#include "onemax/OneMaxGAProblem.hpp"
#include <iostream>

int main() {
    auto best = OneMaxGAProblem{}.run();
    std::cout << "Best fitness: " << best->fitness() << '\n';
    return 0;
}
