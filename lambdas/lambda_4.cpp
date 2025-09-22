// Templated "foreach" with Lambda Callback

#include <array>

template<typename Container, typename Func>

// What does container& do
void forEach(Container &c, Func f) {
    // What does auto &v : c do
    for (auto &v : c) f(v);
}

int main() {
    std::array<int, 4> arr = {1, 2, 3, 4};

    // This line calls a templated function named forEach and passes two parameters:
    // - arr: the container to iterate over
    // - [](int &x) {x *= 2; } - lambda expression that doubles each statement
    forEach(arr, [](int &x) {x *= 2;}); // modify in place


}

// No std::function overhead -> zero-cost callback: no function pointer calls.
// Works for any container.