
#include <iostream>
#include <memory>
#include <vector>

// Example 4: shared_ptr and weak_ptr (shared ownership + non-owning observers).
// Embedded takeaway: shared_ptr is heavier: it allocates a control block (ref counts + deleter).
// Use it sparingly (e.g., component graphs on larger embedded systems). Avoid in hard real-time paths.
//
// Memory: make_shared allocates one heap block holding both the control block and the object (more compact).
//         Each shared_ptr is a small handle (2 pointers on many libcs: one to control block, one to object).
//         weak_ptr holds a pointer to the control block but does not affect the strong count.

struct Telemetry {
    explicit Telemetry(int id) : id(id) { std::cout << "Telemetry(" << id << ") constructed\n"; }
    ~Telemetry() { std::cout << "Telemetry(" << id << ") destructed\n"; }
    int id;
};

int main() {
    auto sp = std::make_shared<Telemetry>(7); // 1 allocation: object + control block
    std::weak_ptr<Telemetry> wp = sp;         // non-owning observer

    std::cout << "use_count = " << sp.use_count() << "\n"; // likely 1

    {
        std::shared_ptr<Telemetry> sp2 = sp; // increments strong count
        std::cout << "use_count (after copy) = " << sp.use_count() << "\n";
    } // sp2 destroyed, strong count decremented

    std::cout << "use_count (after block) = " << sp.use_count() << "\n";

    if (auto locked = wp.lock()) {
        std::cout << "weak_ptr lock OK, id=" << locked->id << "\n";
    }

    sp.reset(); // drops last strong owner -> calls ~Telemetry and frees memory

    if (auto locked = wp.lock()) {
        std::cout << "still alive\n";
    } else {
        std::cout << "object expired; weak_ptr now observes nothing\n";
    }
    return 0;
}
