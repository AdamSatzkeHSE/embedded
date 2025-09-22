// Compile Time Pin configuration
// Embedded boards have multiple GPIO pins with different modes. You can use templates to configure
// them at compile time.

enum class PinMode { Input, Output };

template<int pin, PinMode mode>
class Gpio {
    public:
    static void init() {
        // Hardware specific initialization
        if constexpr(mode == PinMode::Output) {
            // Configure Pin as Output
        }
        else {
            // Configure Pib as Input
        }
    }
};

using LedPin = Gpio<13, PinMode::Output>;

int main() {
    LedPin::init(); // Configure pin 13 as output.
}
