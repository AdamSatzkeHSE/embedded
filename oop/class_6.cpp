// Resource management (RAII) for peripherials

#include <iostream>

void enableClock(int id) {
    std::cout << "[HW] Clock enabled for UART" << id << "\n";
}

void configurePins(int id) {
    std::cout << "[HW] Pins configured for UART" << id << "\n";
}

void disableClock(int id) {
    std::cout << "[HW] Clock disabled for UART" << id << "\n";
}

class UART {
    public:
    UART(int id) : id_(id) { enableClock(id); configurePins(id); }
    ~UART() { disableClock(id_); }

    void send(char c) {
        // On a real MCU, this would write to a UART TX register.
        // Here we just simulate sending
        std::cout << "[UART" << id_ << "] TX: " << c << "\n";
    }

    private:
    int id_;
};

// When you create a UART object it initializes the peripherial
// When it goes out of scope it powers it down.

int main() {
    // Create a UART1 driver; constructor enables clock and configures pins.
    UART uart1(1);

    // Send some characters:
    uart1.send('H');
    uart1.send('i');
    uart1.send('!');

    // When uart1 goes out of scope (end of main), its destructor disables the clock.

    return 0;

}