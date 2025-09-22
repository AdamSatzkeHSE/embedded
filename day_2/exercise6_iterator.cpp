#include <iostream>
#include <vector>

// Exercise 6: Using iterators properly
int main() {
    std::vector<int> data = {1,2,3,4};
    for(std::vector<int>::iterator it = data.begin(); it != data.end(); ++it) {
        *it *= 2;
    }
    for(auto v : data) std::cout << v << " "; // Expected: 2 4 6 8
    std::cout << std::endl;
    return 0;
}
