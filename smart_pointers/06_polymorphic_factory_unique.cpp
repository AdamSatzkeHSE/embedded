
#include <iostream>
#include <memory>
#include <string>

// Example 6: unique_ptr + polymorphic interface via factory (runtime selection).
// Embedded takeaway: If you need runtime polymorphism, return std::unique_ptr<Base> from a factory
// during initialization. The object lives on the heap; unique_ptr ensures cleanup.
// Memory: Each concrete driver has a vtable (one per class). Each instance has a hidden vptr pointer.
//         The pointer (unique_ptr) lives on the stack; the driver object is on the heap.

struct Driver {
    virtual ~Driver() = default;
    virtual void write(const std::string& msg) = 0;
};

struct SpiDriver : Driver {
    void write(const std::string& msg) override {
        std::cout << "[SPI] " << msg << "\n";
    }
};

struct I2cDriver : Driver {
    void write(const std::string& msg) override {
        std::cout << "[I2C] " << msg << "\n";
    }
};

std::unique_ptr<Driver> make_driver(const std::string& which) {
    if (which == "spi")  return std::make_unique<SpiDriver>();
    if (which == "i2c")  return std::make_unique<I2cDriver>();
    return nullptr;
}

int main() {
    auto drv = make_driver("spi"); // heap allocate SpiDriver
    if (drv) drv->write("Hello device"); // virtual dispatch

    drv = make_driver("i2c"); // destroy previous, allocate I2cDriver
    if (drv) drv->write("Hello again");
    // On scope exit, unique_ptr destroys the concrete driver and frees heap memory.
    return 0;
}
