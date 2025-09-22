// In Embedded Systems, we often need access to hardware registers
// at fixed addresses. Using templates lets you create
// strongly typed wrappers

#include <iostream>
#include <cstdint>

template <uintptr_t address>
struct Register {
    static void write(uint32_t value) {
        // reinterpret_cast: "Treat the memory of expression as if it were of type T"
        // "Treat this address as a pointer to a 32-Bit integer"
        *reinterpret_cast<volatile uint32_t *>(address) = value;
    }

    static uint32_t read() {
        return *reinterpret_cast<volatile uint32_t *>(address);
    }
};

constexpr uintptr_t GPIOA_BASE = 0x040040000;
using GPIO_MODER = Register<GPIOA_BASE + 0x00>;

int main() {
    GPIO_MODER::write(0x55555555); // Configure Pins
    uint32_t val = GPIO_MODER::read();
    std::cout << val << "\n";
}