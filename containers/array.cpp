// std::array<T, N>
// Fixed size array
// On stack or as a struct member
// Zero allocation, predictable

#include <array>
#include <iostream>

int main() {
    std::array<int, 3> arr = {1, 2, 3};
    arr[1] = 42;
    for (int x : arr) {
        std::cout << x << " ";
    }
}