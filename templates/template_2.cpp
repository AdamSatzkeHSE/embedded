/**
 * @file template_2.cpp
 * @author Adam Satzke (you@domain.com)
 * @brief 
 * @version 0.1
 * @date 2025-09-21
 * 
 * @copyright Copyright (c) 2025
 * 
 */

 // Using runtime data vs compile-time constants
#include <iostream>

template<typename T> // "I am declaring a type parameter named T"
T square(T x) {
    return x * x;
}

int main(void) {
    int n;
    std::cin >> n;
    square<int>(n); // When I call square<int>(...), the compiler substitutes T = int.
}