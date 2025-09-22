#include <iostream>

class Base {
    public:
    void foo(int) {
        std::cout << "Base foo(int)\n";
    }

    void foo(double) {
        std::cout << "Base foo(double)\n";
    }
};

class Derived : public Base {
    public:
    using Base::foo; // Bring both foo(int) and foo(double) into Derive
    void foo(std::string) {
        std::cout << "Derived foo(string)\n";
    }
};

int main(void) {
    printf("Which one will be used?\n");
    Derived d;

    d.foo(42); // calls Base::foo(int)
    d.foo(3.14); // calls Base::foo(double)
    d.foo("hello") // calls Derived::foo(string)
}