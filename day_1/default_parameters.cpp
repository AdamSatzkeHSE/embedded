// C-Style
// #include <stdio.h>
// int add_default(int a, int b)
// {
//     return a + b;
// }

// int main()
// {
//     printf("%d\n", add_default(2, 5)); // must pass both arguments
// }

// C++ Style
#include <iostream>
int add_default(int a, int b=5)
{
    return a + b;
}

int main(void)
{
    std::cout << add_default(2) << "\n"; // only one argument necessary. b is optional.
}