// smart_fix.cpp
#include <iostream>
#include <memory>
#include <stdexcept>

bool some_error() { return true; }
void risky_function() { throw std::runtime_error("Oops!"); }

void safe() {
    auto p = std::make_unique<int>(42); // automatic cleanup
    if (some_error()) return;           // no leak on early return
    risky_function();                   // no leak on exception
} // p goes out of scope, memory freed automatically

int main() {
    try {
        safe();
    } catch (const std::exception& e) {
        std::cout << "Caught: " << e.what() << "\n";
    }
    std::cout << "No leaks, no double delete\n";
    return 0;
}
