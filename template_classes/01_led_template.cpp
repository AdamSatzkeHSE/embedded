
#include <iostream>

// Example 1: Pin-fixed LED driver using a non-type template parameter.
// In embedded code, Pin would be a GPIO number. Here we just simulate output.
// No dynamic allocation: object lives on the stack; only contains 'state_' and no vtable.

template<int Pin>
class LED {
public:
    LED() : state_(false) {}

    void on()  { state_ = true;  log("ON");  }
    void off() { state_ = false; log("OFF"); }

    bool state() const { return state_; }
    static constexpr int pin() { return Pin; }

private:
    bool state_;

    static void log(const char* what) {
        std::cout << "[LED pin " << Pin << "] -> " << what << "\n";
    }
};

int main() {
    LED<13> statusLed;       // object allocated on the stack (automatic storage)
    LED<12> errorLed;        // separate instantiation; code may be specialized per Pin

    statusLed.on();
    errorLed.off();

    std::cout << "sizeof(LED<13>) = " << sizeof(statusLed) << " bytes\n";
    std::cout << "sizeof(LED<12>) = " << sizeof(errorLed)  << " bytes\n";
    return 0;
}
