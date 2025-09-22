// ownership_confusion.cpp
#include <iostream>

void foo(int* ptr) {
    delete ptr;  // assumes ownership and deletes
}

int main() {
    int* p = new int(42);
    foo(p);      // foo deletes p
    delete p;    // double delete here
    std::cout << "Likely crash or corruption\n";
    return 0;
}
