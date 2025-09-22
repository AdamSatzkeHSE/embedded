/** 
 * If you want the argument itself to be a compile-time constant
 * but not nexessarily the function result, you can pass it
 * as a non-type template parameter
 * 
 */

 // Function template factorial - Allows to allocate memory for function parameters at compile time.
template<int N>
constexpr int factorial() {
    if constexpr (N <= 1) {
        return 1;
    }
    else {
        return N * factorial<N-1>();
    }
}

int main() {
    constexpr int f = factorial<5>(); // computed at compile time
}
