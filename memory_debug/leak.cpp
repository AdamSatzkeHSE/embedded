// leak.cpp
#include <iostream>

void leak() {
    int* p = new int(42);  // allocate on heap
    // forgot delete p;    // memory leaked here
}

int main() {
    for (int i = 0; i < 100000; ++i)
        leak();            // leaks memory repeatedly
    std::cout << "Finished leaking memory\n";
    return 0;
}
