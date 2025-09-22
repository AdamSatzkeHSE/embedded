// Inheritance for different types of LEDs

class LED {
    public:
    LED(int pin) : pin_(pin) {}

    // What virtual does:
    // The function can be overridden in derived classes.
    // Calls to the function through a base pointer or reference will go to the derived
    // class implementation at runtime.

    virtual void on() {/* GPIO write */}
    virtual void off() { /* GPIO write */}
    virtual ~LED() {}

    protected:
    int pin_;
};

class InvertedLED : public LED {
    public:
    using LED::LED; // inherit constructor

    // What override does:
    // 
    void on() override { /* write low */}
    void off() override { /* write high */}

    protected:
    int pin_;
};

// The subclass changed behavior while sharing base interface.
// In embedded systems:
// Use virtual/override only when you need runtime polymorphism

// - Multiple implementations of the same interface known only at runtime
// - Drivers you load/configure dynamically
// - Callbacks from a generic API to different implementations.

class Sensor {
    public:
    virtual int read() = 0; // 
};

class TemperatureSensor : public Sensor {
    public:
    int read() override { return readTemperature(); }

    private:
    float readTemperature() {
        // Sensor code here.
    }

};

class PressureSensor : public Sensor {
    public:
    int read() override { return readPressure(); }

    private:
    float readPressure() {
        // Sensor code here.
    }
};

// Same code can handle any sensor:
int average(Sensor * s) { return s -> read(); }

// When not to use in Embedded systems
// - The concrete type is known at compile time
// - You care about absolute minimal flash/RAM
// - You need deterministic timing with no indirect jumps

// In these cases avoid virtual and use:
// - Templates (compile-time polymorphism, zero overhead)
// - Function pointers or delegates for callbacks
// 
// These remove vtable and vptrs completely.
