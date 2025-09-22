// Templates for Zero-Overhead Drivers

template<int Pin>
class LED {
    public:
    static void on() { /* directly register write */ }
    static void off() { /* direct register write */}

};

// - No virtual calls, no per-object storage - compiler generates specialized code for each pin at compile time.
// - Very common high-performance embedded libraries (ST's HAL templates, Arduino core, etc.)

