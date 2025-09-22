// std::deque<T>
// - Double-ended queue, fast push-pop fron/back
// Internally segmented memory (not fully contiguous)

#include <deque>
#include <iostream>

int main() {
    std::deque<int> dq = {1, 2, 3};
    dq.push_front(0);         // add at front
    dq.push_back(4);          // add at end
    for (int x : dq) std::cout << x << " ";
}