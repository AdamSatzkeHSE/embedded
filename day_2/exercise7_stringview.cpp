#include <iostream>
#include <string_view>

// Exercise 7: Using string_view to avoid copying
void printStatus(std::string_view status) {
    std::cout << "Status: " << status << std::endl;
}

int main() {
    std::string status = "OK";
    printStatus(status); // Expected: Status: OK
    return 0;
}
