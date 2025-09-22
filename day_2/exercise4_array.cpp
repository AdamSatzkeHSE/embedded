#include <iostream>
#include <array>

// Exercise 4: Correct implementation of fixed-size arrays
int main() {
    std::array<int,5> values = {1,2,3,4,5};
    
    for(auto val : values) {
        std::cout << val << " ";
    }
    
    std::cout << std::endl;
    return 0;
}
