#include <iostream>
#include <vector>

// Exercise 10: Using const references for efficiency
void printValues(const std::vector<int> &vals) {
    for(auto v : vals) std::cout << v << " ";
    std::cout << std::endl;
}

int main() {
    std::vector<int> vals = {5,10,15};
    printValues(vals); // Expected: 5 10 15
    return 0;
}
