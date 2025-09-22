#include <iostream>

// Exercise 2: Pointers to handle data
int main() {
    int value = 42;

    int* ptr = &value;

    *ptr = 55; // Modify through pointer

    std::cout << "Value: " << value << std::endl; // Expected: 55
    
    return 0;
}
