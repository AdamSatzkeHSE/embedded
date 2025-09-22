
#include <iostream>
#include <memory>
#include <cstdint>

// Example 2: unique_ptr with a custom deleter to manage a non-memory resource (simulated UART handle).
// Embedded takeaway: use unique_ptr<T, Deleter> to guarantee that your "close"/"disable clock"
// path runs exactly once, even on early returns or exceptions (if enabled).
// Memory: The UART handle here is heap-allocated for simulation. On a real MCU it could be a register
//         mapped struct; the deleter would then disable clocks, free DMA, etc. Note that a stateful
//         deleter increases the size of unique_ptr.

struct UartHandle {
    int id;
    explicit UartHandle(int i) : id(i) {
        std::cout << "[UART" << id << "] open\n";
    }
    ~UartHandle() {
        std::cout << "[UART" << id << "] raw memory freed\n";
    }
};

// Simulate "close" workflow that must run before memory free.
struct UartCloser {
    void operator()(UartHandle* h) const noexcept {
        if (!h) return;
        std::cout << "[UART" << h->id << "] disable IRQ, flush TX, power down\n";
        delete h; // finally free heap memory (simulated resource teardown)
    }
};

int main() {
    using UPtr = std::unique_ptr<UartHandle, UartCloser>;
    std::cout << "sizeof(UPtr) = " << sizeof(UPtr) << " bytes (may be larger than a raw pointer)\n";

    UPtr uart{ new UartHandle(1) }; // allocates UartHandle on heap
    std::cout << "Using UART " << uart->id << "\n";

    // Early return would still execute UartCloser via ~unique_ptr.
    // On scope exit: UartCloser runs, then memory is freed.
    return 0;
}

// What it does: Wraps a simulated UartHandle with a unique_ptr<UartHandle, UartCloser>. The deleter performs shutdown steps (disable IRQ, flush, power down) and then frees memory.

// Memory behavior:

// The handle object is on the heap.

// The unique_ptr stores a pointer + deleter; with a stateful deleter, unique_ptr can be larger than a raw pointer.

// Why it’s nice: Guarantees the “close” sequence runs exactly once, even on early returns.

// Embedded note: In real firmware the deleter would disable the peripheral clock, free DMA, etc.