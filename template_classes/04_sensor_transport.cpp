
#include <iostream>

// Example 4: Policy-based design — Sensor<Transport>
// The Sensor class is a template over a Transport policy (I2C/SPI/UART/etc.).
// No virtuals, so no vtable/vptr. The chosen Transport becomes a data member.
// Memory: Sensor<Transport> size == sizeof(Transport) (plus padding).
// Everything resolved at compile time for zero-overhead abstraction.

struct I2CTransport {
    void init()       { std::cout << "[I2C] init\n"; }
    int  read() const { std::cout << "[I2C] read\n"; return 42; }
};

struct SPITransport {
    void init()       { std::cout << "[SPI] init\n"; }
    int  read() const { std::cout << "[SPI] read\n"; return 99; }
};

template<typename Transport>
class Sensor {
public:
    void init()        { t_.init(); }
    int  readValue()   const { return t_.read(); }
private:
    Transport t_; // embedded by value; no heap, no indirection
};

int main() {
    Sensor<I2CTransport> temp;
    Sensor<SPITransport> pressure;

    temp.init();
    pressure.init();

    std::cout << "temp = " << temp.readValue() << "\n";
    std::cout << "pressure = " << pressure.readValue() << "\n";

    std::cout << "sizeof(I2CTransport) = " << sizeof(I2CTransport) << "\n";
    std::cout << "sizeof(Sensor<I2CTransport>) = " << sizeof(temp) << "\n";
    std::cout << "sizeof(SPITransport) = " << sizeof(SPITransport) << "\n";
    std::cout << "sizeof(Sensor<SPITransport>) = " << sizeof(pressure) << "\n";
    return 0;
}
