// std::list<T>
// - Doubly linked list
// - Each node allocated separately (heap overhead)
// Predictable insert/erase anywhere, but a lot of pointers.

#include <list>
#include <iostream>

int main() {
    std::list<int> lst = {1, 2, 3};
    lst.push_front(0);
    lst.push_back(4);
    lst.remove(2);            // erase by value
    for (int x : lst) std::cout << x << " ";
}