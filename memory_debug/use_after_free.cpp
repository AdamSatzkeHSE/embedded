// use_after_free.cpp
#include <iostream>

int main() {
    int* p = new int(42);
    delete p;
    // pointer still points to freed memory
    std::cout << *p << "\n"; // undefined behavior
    return 0;
}
