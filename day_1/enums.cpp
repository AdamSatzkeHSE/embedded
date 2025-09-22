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

// C++ Style
// #include <iostream>
// enum class Color {RED, GREEN, BLUE};
// int main()
// {
//     Color c = Color::RED;
//     std::cout << "Color is \n";
// }