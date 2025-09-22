// early_return.cpp
#include <iostream>

bool some_error() { return true; }

void leak_on_error() {
    int* p = new int(42);
    if (some_error()) return; // forgot delete p
    delete p;
}

int main() {
    leak_on_error();
    std::cout << "Memory leaked if error occurred\n";
    return 0;
}
