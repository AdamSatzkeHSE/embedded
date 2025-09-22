// C-Style
// #include <stdio.h>
// struct Point {int x; int y;};
// void printPoint(struct Point p)
// {
//     printf("(%d, %d)\n", p.x, p.y);
// }

// int main(void)
// {
//     struct Point p = {1, 2};
//     printPoint(p);
// }

// C++ Style
#include <iostream>
struct Point 
{
    int x;
    int y;
    void print()
    {
        std::cout << "Hello World" << "\n";
    }
};

int main(void)
{
    Point p {1, 2};
    p.print();
}