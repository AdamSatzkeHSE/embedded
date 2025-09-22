
#include <iostream>
#include <memory>
#include <cstddef>
#include <new>
#include <type_traits>

// Example 5: unique_ptr + a small fixed object pool (no heap).
// Embedded takeaway: You can avoid the heap entirely by providing a pool allocator and using a custom
// deleter that returns objects to the pool. Allocation is O(N) scan here for simplicity.
// Memory: The pool is a static buffer inside ObjectPool; objects are constructed via placement new.
//         unique_ptr holds a stateful deleter (pointer to the pool), so its size increases (2 pointers).

template<typename T, std::size_t N>
class ObjectPool {
public:
    ObjectPool() : used{} {}

    template<typename... Args>
    T* create(Args&&... args) {
        for (std::size_t i = 0; i < N; ++i) {
            if (!used[i]) {
                used[i] = true;
                void* slot = static_cast<void*>(&storage[i]);
                return new (slot) T(std::forward<Args>(args)...); // placement new
            }
        }
        return nullptr; // pool full
    }

    void destroy(T* p) {
        if (!p) return;
        std::uintptr_t begin = reinterpret_cast<std::uintptr_t>(&storage[0]);
        std::uintptr_t end   = reinterpret_cast<std::uintptr_t>(&storage[N]);
        std::uintptr_t addr  = reinterpret_cast<std::uintptr_t>(p);
        if (addr < begin || addr >= end) {
            // Not from this pool
            return;
        }
        std::size_t index = (addr - begin) / sizeof(Storage);
        p->~T();       // call destructor
        used[index] = false;
    }

private:
    using Storage = typename std::aligned_storage<sizeof(T), alignof(T)>::type;
    Storage storage[N];
    bool used[N];
};

template<typename T, std::size_t N>
struct PoolDeleter {
    ObjectPool<T,N>* pool{};
    void operator()(T* p) const noexcept {
        if (pool) pool->destroy(p);
    }
};

struct Task {
    int id;
    explicit Task(int i) : id(i) {
        std::cout << "Task(" << id << ") constructed\n";
    }
    ~Task() {
        std::cout << "Task(" << id << ") destructed\n";
    }
};

int main() {
    ObjectPool<Task, 2> pool;

    using UPtr = std::unique_ptr<Task, PoolDeleter<Task,2>>;
    std::cout << "sizeof(UPtr) = " << sizeof(UPtr) << " bytes (pointer + deleter with pool ptr)\n";

    // Allocate two tasks from the pool (no heap)
    Task* t1 = pool.create(1);
    Task* t2 = pool.create(2);
    // Wrap in unique_ptr so they return to the pool automatically
    UPtr p1{t1, PoolDeleter<Task,2>{&pool}};
    UPtr p2{t2, PoolDeleter<Task,2>{&pool}};

    // Third allocation fails (pool full)
    Task* t3 = pool.create(3);
    std::cout << "t3 is " << (t3 ? "OK" : "nullptr (pool full)") << "\n";

    // Release one object; it returns to the pool
    p1.reset(); // calls destructor and marks slot free
    // Now allocation succeeds
    t3 = pool.create(3);
    UPtr p3{t3, PoolDeleter<Task,2>{&pool}};

    // On scope exit, remaining tasks return to the pool automatically
    return 0;
}

// What it does: Implements a tiny fixed-size pool (array of properly aligned storage). 
// Constructs Task objects in place with placement new and returns them to the pool via a custom deleter in unique_ptr.

// Memory behavior:

// All storage is inside the pool (static buffer). No heap.

// unique_ptr has a stateful deleter (it holds the pool pointer). 
// On reset/destroy: calls destructor and marks the slot free.

// Embedded note: This is a common technique to use smart-pointer ergonomics without dynamic allocation. 
// Allocation becomes deterministic.