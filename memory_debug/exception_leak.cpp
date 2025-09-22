// exception_leak.cpp
#include <iostream>
#include <stdexcept>

void risky_function() {
    throw std::runtime_error("Oops!");
}

int main() {
    try {
        int* p = new int(42);
        risky_function(); // throws before delete
        delete p;         // never reached
    } catch (const std::exception& e) {
        std::cout << "Caught: " << e.what() << "\n";
    }
    // p was leaked
    return 0;
}
