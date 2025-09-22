// C-Style
// #include <stdio.h>
// #define SQUARE(x) ((x)*(x))

// int main(void)
// {
//     printf("%d\n", SQUARE(5));
// }

// C++-Style
#include <iostream>
inline int square(int x) {return x * x;}
int main(void)
{
    std::cout << square(5) << "\n";
}