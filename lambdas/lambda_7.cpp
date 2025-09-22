// Function optimization - No more function pointers

// before: void buttonHandler();

// Now:
// - No separate global variable for state
// - State captured by reference or by value right in the lambda object.
// - Only the necessary bytes are stored in flash / stack
int main() {
    int counter = 0;
    button.onPress([&counter] {
        counter++;
        toggleLED();
    });
}