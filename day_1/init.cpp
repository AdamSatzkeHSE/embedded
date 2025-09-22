/**
 * @file templates.cpp
 * @author Adam Satzke 
 * @brief Default templates in C and C++
 * @version 0.1
 * @date 2025-09-20
 * 
 * @copyright Copyright (c) 2025
 * 
 */

// Default initialization

// C-Style
// #include <stdio.h>
// int main()
// {
//     int x; // uninitialized
//     printf("x = %d\n", x);
//     return 0;
// }

// // C++ Style
// #include <iostream>
// int main()
// {
//     int x{}; // zero-initialized
//     std::cout << "x = " << x << "\n";
// }

// // Constants (#define vs constexpr)
// // C-Style
// #include <stdio.h>
// #define SIZE_1 10

// int main()
// {
//     int arr[SIZE_1];
//     printf("Array size: %lu\n", sizeof(arr));
//     return 0;
// }

// C++ Style
// #include <iostream>
// constexpr int SIZE_2 = 10;
// int main() {
//     int array[SIZE_2];
//     std::cout << "Array size: " << sizeof(array) << "\n";
// }

// Typed Enums
// C-Style:
#include <stdio.h>
enum Color {RED, GREEN, BLUE};
int main() 
{
    enum Color c = RED;
    printf("Color = %d\n", c);
    return 0;
}
