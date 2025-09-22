// std::vector<T>
// - Dynamic array (contiguous memory)
// - Fast random access
// - May reallocate

#include <vector>
#include <iostream>

int main() {
    std::vector<int> v;
    v.push_back(1);
    v.push_back(2);
    v.reserve(10);
    for (int x : v) {
        std::cout << x << " ";
    }
}