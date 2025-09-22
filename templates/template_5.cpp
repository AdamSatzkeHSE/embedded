// Template based Drivers
// You can write a generic driver for a peripherial (UART, SPI) that is specialized
// for a specific hardware instance.

#include <cstdint>

template<typename UartRegs>
class UartDriver {
    public:
    static void init(int32_t baudrate) {
        // Configure UART register
        UartRegs::configure(baudrate);
    }

    static void send(uint8_t data) {
        UartRegs::sendByte(data);
    }
};

// Hardware specific register interface
struct Uart1Regs {
    static void configure(uint32_t baudrate) {
        // Set baudrate for UART1
    }

    static void sendByte(uint8_t data) {
        // Write data to UART1 TX register
    }
};

using Uart1 = UartDriver<Uart1Regs>;

int main() {
    Uart1::init(9600);
    Uart1::send('A');
}
