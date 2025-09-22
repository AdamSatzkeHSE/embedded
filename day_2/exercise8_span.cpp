#include <iostream>
#include <array>
#include <span>

// Exercise 8: Using span to view buffers
void printBuffer(std::span<const int> buffer) {
    for(auto v : buffer) std::cout << v << " ";
    std::cout << std::endl;
}

int main() {
    std::array<int,4> buf = {1,2,3,4};
    printBuffer(buf); // Expected: 1 2 3 4
    return 0;
}
