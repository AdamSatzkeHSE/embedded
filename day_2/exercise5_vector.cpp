#include <iostream>
#include <vector>

// Exercise 5: Using vectors carefully
int main() {
    std::vector<int> readings;

    readings.reserve(5); // Pre-allocate to avoid reallocations

    for(int i=0; i<5; i++)
    readings.push_back(i*10);

    for(auto val : readings) 
    std::cout << val << " ";
    std::cout << std::endl; // Expected: 0 10 20 30 40
    return 0;
}
