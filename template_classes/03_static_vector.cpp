
#include <iostream>
#include <new>          // placement new
#include <type_traits>
#include <cstddef>
#include <utility>

// Example 3: StaticVector<T, N> — fixed-capacity vector with no dynamic allocation.
// Uses an internal raw byte buffer and placement new to construct elements in-place.
// This works with non-trivial types too (calls destructors).
// Memory: the storage_ array is inside the object; no heap is used.

template<typename T, std::size_t N>
class StaticVector {
public:
    StaticVector() noexcept : sz_(0) {}

    ~StaticVector() { clear(); }

    std::size_t size() const noexcept { return sz_; }
    static constexpr std::size_t capacity() noexcept { return N; }
    bool empty() const noexcept { return sz_ == 0; }
    bool full()  const noexcept { return sz_ == N; }

    T& operator[](std::size_t i)             { return *ptr(i); }
    const T& operator[](std::size_t i) const { return *ptr(i); }

    template<typename... Args>
    bool emplace_back(Args&&... args) {
        if (full()) return false;
        new (&storage_[sz_]) T(std::forward<Args>(args)...); // placement new
        ++sz_;
        return true;
    }

    bool push_back(const T& v) {
        return emplace_back(v);
    }
    bool push_back(T&& v) {
        return emplace_back(std::move(v));
    }

    void pop_back() {
        if (empty()) return;
        --sz_;
        std::destroy_at(ptr(sz_)); // call destructor for non-trivial T
    }

    void clear() {
        while (!empty()) pop_back();
    }

    T* data()             { return reinterpret_cast<T*>(storage_); }
    const T* data() const { return reinterpret_cast<const T*>(storage_); }

private:
    // Properly aligned uninitialized storage for N objects of T
    alignas(T) unsigned char storage_[sizeof(T) * N];
    std::size_t sz_;

    T*       ptr(std::size_t i)       { return reinterpret_cast<T*>(&storage_[i * sizeof(T)]); }
    const T* ptr(std::size_t i) const { return reinterpret_cast<const T*>(&storage_[i * sizeof(T)]); }
};

struct Packet {
    int id;
    Packet(int id_) : id(id_) { std::cout << "Packet(" << id << ") constructed\n"; }
    ~Packet() { std::cout << "Packet(" << id << ") destructed\n"; }
};

int main() {
    StaticVector<Packet, 3> q; // object on the stack; holds space for 3 Packets

    q.emplace_back(1);
    q.emplace_back(2);
    q.emplace_back(3);
    bool ok = q.emplace_back(4); // should fail (full)
    std::cout << "emplace_back(4) -> " << (ok ? "OK" : "FULL") << "\n";

    std::cout << "q.size() = " << q.size() << ", capacity = " << q.capacity() << "\n";
    std::cout << "sizeof(StaticVector<Packet,3>) = " << sizeof(q) << " bytes\n";

    q.pop_back(); // destroys Packet(3)
    q.clear();    // destroys remaining Packets
    return 0;
}


// 3) Static vector (StaticVector<T, N>) with placement new

// File: 03_static_vector.cpp

// What it does
// A vector-like container with fixed capacity.
// Uses an internal raw byte buffer and placement new to construct elements in place.

// Calls destructors for non-trivial types.
// Why it’s embedded-friendly

// You get the ergonomics of std::vector without any heap.
// Works with non-trivial objects (e.g., drivers or packets) because it calls destructors.
// Memory behavior

// alignas(T) unsigned char storage_[sizeof(T)*N]; is the only storage for elements — inside the object.
// size_t sz_ tracks how many elements are constructed.
// emplace_back constructs in place; pop_back/clear destroy in place.
// No heap; completely deterministic size.