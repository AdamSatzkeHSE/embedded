
#include <iostream>
#include <array>
#include <cstddef>

// Example 2: Fixed-capacity ring buffer: template<typename T, size_t N>
// Embedded-friendly: no heap; storage is an std::array<T, N> inside the object.
// The object can be placed on the stack or statically; the buffer is contiguous in the object.

template<typename T, std::size_t N>
class RingBuffer {
public:
    bool push(const T& v) {
        if (full()) return false;
        buf_[head_] = v;
        head_ = (head_ + 1) % N;
        ++count_;
        return true;
    }

    bool pop(T& out) {
        if (empty()) return false;
        out = buf_[tail_];
        tail_ = (tail_ + 1) % N;
        --count_;
        return true;
    }

    bool empty() const { return count_ == 0; }
    bool full()  const { return count_ == N; }
    std::size_t size() const { return count_; }
    static constexpr std::size_t capacity() { return N; }

private:
    std::array<T, N> buf_{};      // stored inside this object (no heap)
    std::size_t head_ = 0;
    std::size_t tail_ = 0;
    std::size_t count_ = 0;
};

int main() {
    RingBuffer<int, 4> rb; // 4 * sizeof(int) + a few size_t counters; lives on stack

    std::cout << "Capacity = " << rb.capacity() << "\n";
    for (int i = 1; i <= 5; ++i) {
        bool ok = rb.push(i * 10);
        std::cout << "push " << (i*10) << (ok ? " OK" : " FULL") << "\n";
    }

    int v;
    while (rb.pop(v)) {
        std::cout << "pop " << v << "\n";
    }

    std::cout << "sizeof(RingBuffer<int,4>) = " << sizeof(rb) << " bytes\n";
    return 0;
}


// What it does

// A classic circular queue with push/pop and full()/empty().
// Backing store is std::array<T, N> inside the object.

// Why it’s embedded-friendly
// No dynamic allocation; capacity known at compile time.
// Deterministic memory footprint and timing.
// Memory behavior
// One contiguous block for N elements of T, inside the object (stack or static, depending on where you create it).
// Three size_t counters and an index — also inside the object.
// No heap; no fragmentation.