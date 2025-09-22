
#include <iostream>
#include <memory>

// Example 1: Basic std::unique_ptr for exclusive ownership.
// Embedded takeaway: prefer unique_ptr when you must use the heap (e.g., during init).
// Memory: unique_ptr is a small object (typically just one pointer) living wherever you declare it
//         (stack or member). The managed object lives on the heap. No control block is allocated.

struct Packet {
    int id;
    explicit Packet(int i) : id(i) {
        std::cout << "Packet(" << id << ") constructed\n";
    }
    ~Packet() {
        std::cout << "Packet(" << id << ") destructed\n";
    }
};

int main() {
    std::cout << "sizeof(std::unique_ptr<Packet>) = " << sizeof(std::unique_ptr<Packet>) << " bytes\n";

    // Allocate on the heap at initialization (e.g., system startup) and never in ISR/real-time path.
    auto p = std::make_unique<Packet>(42); // one heap allocation for Packet

    std::cout << "Packet id = " << p->id << "\n";

    // Transfer ownership (move) - no allocation or copy of Packet, only pointer move.
    auto q = std::move(p);
    std::cout << "p is " << (p ? "not null" : "null") << ", q->id = " << q->id << "\n";

    // When q goes out of scope, ~Packet runs and the heap memory is freed automatically.
    return 0;
}

// What it does: Allocates a Packet on the heap using std::make_unique. Transfers ownership via std::move. Destructor fires automatically when the unique_ptr goes out of scope.

// Memory behavior:

// unique_ptr itself is tiny (typically one pointer) and lives where you declare it (stack / as a member).

// The Packet lives on the heap (1 allocation).

// No control block is allocated (unlike shared_ptr).

// Embedded note: If you must allocate, do it at init time; avoid allocation in ISRs or hard real-time paths.
