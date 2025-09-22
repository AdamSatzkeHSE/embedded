#include <iostream>
#include <string>

// Exercise 1: Simple string manipulation without dynamic allocation
int main() {
    std::string input = "Sensor";
    
    // Append a suffix safely
    input += "_OK";
    std::cout << "Status: " << input << std::endl; // Expected: Sensor_OK
    return 0;
}
