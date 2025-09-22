// A simple class for an LED.

// Concept: Encapsulating a peripherial into a class


#include <iostream>

class LED {
    public:
    // Constructor LED()
    // (int pin): parameter
    // next comes the initializer list pin_(pin), state_(false)
    LED(int pin) : pin_(pin), state_(false) {/* Here we can do more initialization tasks*/}

    void on() { state_ = true; /* GPIO write high */ }
    void off() {state_ = false; /* GPIO write low */ }

    void print() const {
        std::cout << "LED on pin " << pin_ << (state_ ? " is ON\n" : " is OFF\n");
    }

    private:
    int pin_;
    bool state_;

};

int main() {
    LED led_1(13);
    led_1.on();
    led_1.print();
    led_1.off();
    led_1.print();

}