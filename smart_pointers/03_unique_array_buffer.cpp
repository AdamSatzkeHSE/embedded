
#include <iostream>
#include <memory>
#include <cstdint>

// Example 3: unique_ptr for arrays -> std::unique_ptr<uint8_t[]>
// Embedded takeaway: for large variable-size buffers allocated at init, use unique_ptr<T[]> to manage them.
// Memory: One contiguous heap block of size N * sizeof(T). unique_ptr<T[]> holds only a pointer and calls
//         delete[] automatically.

int main() {
    const std::size_t N = 1024;
    auto buf = std::make_unique<uint8_t[]>(N); // one heap allocation of 1024 bytes

    // Use the buffer
    for (std::size_t i = 0; i < N; ++i) buf[i] = static_cast<uint8_t>(i & 0xFF);

    // Demonstrate addresses (contiguous)
    std::cout << "buf[0] addr = " << static_cast<void*>(&buf[0])
              << ", buf[N-1] addr = " << static_cast<void*>(&buf[N-1]) << "\n";

    // On scope exit, delete[] runs automatically.
    return 0;
}


// What it does: Allocates a contiguous uint8_t buffer (N bytes) with std::make_unique<uint8_t[]>(N).

// Memory behavior:

// One heap block of N * sizeof(uint8_t).

// unique_ptr<T[]> deletes with delete[] automatically.

// Embedded note: Great for variable-size buffers allocated at startup; avoid frequent resizing at runtime.