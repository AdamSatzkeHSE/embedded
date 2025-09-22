// ISR-Friendly Lambdas

// A no-capture Lambda can decay to a function pointer
using Callback = void(*) ();

void registerIsr(Callback cb);

struct GPIO {
    int ODR;
};

int main() {

    registerIsr([] {
        GPIO -> ODR ^= (1 << 5); // Toogle pin
    });
}
