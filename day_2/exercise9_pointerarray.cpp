#include <iostream>

// Exercise 9: Array and pointer arithmetic
int main() {
    int arr[3] = {10,20,30};
    int* p = arr; // points to first element
    *(p+1) = 25; // modify second element
    for(int i=0;i<3;i++) std::cout << arr[i] << " "; // Expected: 10 25 30
    std::cout << std::endl;
    return 0;
}
