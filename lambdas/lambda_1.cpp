/** 
 * Rules for Lambdas in Embedded Systems:
 * - Use no-capture Lambdas for ISR-Style callbacks -> compile to plain function pointer.
 * - Capture minimal state (by reference or by value) to keep the object small.
 * - Avoid std::function unless you're sure of its small buffer size
 * - Leverage constexpr lambdas to build tables at compile time.
 */

// Simulation of button press
#include <iostream>
#include <functional>

bool ledState = false;

void toggleLED() {
    ledState = !ledState;
    std::cout << "LED is now " << (ledState ? "ON" : "OFF") << "\n";
}

// Simulated Button class for registering a press callback
class Button {
    public:
    // accept any callable with a signature void()
    void onPress(std::function<void()> cb) {
        callback = cb;
    }

    void press() {
        if (callback) {
            callback();
        }
    }

    std::function<void()> callback;
};

int main() {
    Button button;

    int counter = 0;

    // Register a lambda that captures counter by reference
    button.onPress([&counter] {
        counter++;
        toggleLED();
        std::cout << "Button Pressed " << counter << " times\n";
    });

    // Simulate pressing the button 3 times.
    button.press();
    button.press();
    button.press();

    // at this point counter == 3, LED toggled 3 times.
    std::cout << "Final counter =  " << counter << "\n";

    return 0;
}


// No captures -> the lambda is essentialy a plain function pointer
// Great for ISRs or driver callbacks

