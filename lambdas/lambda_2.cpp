#include <array>
#include <iostream>

// Using lambdas for inline filtering.
// Good for quickly expressing conditions or transformations
std::array<int, 5> ADC = {512, 523, 500, 511, 515};
auto printAbove = [](int x) {
    if (x > 512) std::cout << x << " ";
};

int main() {
    // ranged - based for loop: "iterate over every element of this container."
    // ADC is a container (std::array<int, 5)
    // "For each element in ADC, copy it into a new variable v, then run the loop body."
    for (auto v : ADC) {
        printAbove(v);
    }

    // The same as:
    // for (std::array<int, 5>::iterator it = ADC.begin(); it != ADC.end(); ++it) {
    //     auto v = *it;
    //     // use v
    // }
}
