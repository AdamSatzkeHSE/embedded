#include <iostream>

// Exercise 3: References for safe parameter passing
void increment(int &x) {
    x++;
}

int main() {
    int counter = 10;

    increment(counter);

    std::cout << "Counter: " << counter << std::endl; // Expected: 11
    
    return 0;
}
