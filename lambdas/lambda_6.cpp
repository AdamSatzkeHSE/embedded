// Compile - Time State Machines

#include <array>

template<typename F>
constexpr void runStates(F f) {
    f(0);
    f(1);
    f(2);
}

constexpr auto states = [] {
    std::array<int, 3> a{};
    runStates([&] (int s) {
        a[s] = s * s;
    });

    return a;
}();

// Uses lambda at compile time to populate a table of state transitions.
// Zero runtime cost; just a static array in flash.

