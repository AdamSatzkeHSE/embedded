// static_cast<NewType> (expression)
// asks the compiler to convert expression to NewType using compiler time rules

// It can do:
// Numeric conversions (int -> float, float -> int, etc.)
// Pointer conversions in an inheritance hierarchy (Base * -- Derived * if allowed)

// Converting void * back to a typed pointer.

int main() { 
    int i = 42;
    float f = static_cast<float> (i); // i -> float

    // C-Style cast
    float f2 = (float) i;
    // In this case, (float) "does everything"
    // const_cast
    // static_cast
    // reinterpret_cast
    // until something works

    // this makes them harder to read and less safe.
}

// Difference to C-Style cast.


