#include <array>
#include <cmath>
#include <iostream>

// Template generates a table of N sine values at compile time.
// The compiler executes the loop at compile time (because the function is constexpr)
// and produces a std::array<float, 10> filled with sine values in your binary
template <std::size_t N>
constexpr std::array<float, N> makeSineTable() {
    std::array<float, N> table {};
    for (std::size_t i = 0; i < N; ++i) {
        float angle = static_cast<float>(i) * 3.1415f / 180.0f; // degress to Rad
        table[i] = std::sin(angle);
    }

    retrun table;
}

// Template function that uses typename to declare a nested dependent type
template <typename Container>
void printContainer(const Container &c) {
    // We need typename here because Container::const_iterator depends on template parameter
    for (typename Container::const_iterator it = c.begin(); it != c.end(); ++it) {
        std::cout << *it << " ";
    }
    std::cout << "\n";
}

int main() {
    // Build a sine lookup table at compile time
    constexpr auto sineTable = makeSineTable<10>(); // 10 entries

    // Use the typename-dependent template function to print it.
    // - Inside printContainer, we don't know what container is until template instantiation.
    // - Container::const_iterator could be a type or a static member; we must tell the compiler it's a
    // type using the typename keyword.
    printContainer(sineTable);

    // At runtime you can index into the table with zero cost:
    std::size_t idx = 3;
    std::cout << "Value at index" << idx << ": " << sineTable[idx] << "\n";
}

// Result: at runtime, sineTable is just a static array in flash/ROM
// The iteration uses a template that works for every container.

/** Why this is used in Embedded Systems */
/**
 * - Use of constexpr and templates to precompute tables
 * - Store them in Flash/ROM
 * - Iterate safely with typename disambiguating dependent types.
 */