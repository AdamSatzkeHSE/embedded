// double_delete.cpp
#include <iostream>

int main() {
    int* p = new int(42);
    delete p;
    delete p; // undefined behavior: double delete
    std::cout << "This may crash or corrupt memory\n";
    return 0;
}
