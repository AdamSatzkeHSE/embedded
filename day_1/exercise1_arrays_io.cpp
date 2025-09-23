// Exercise 1: Read sensor values into an array and print them
#include <iostream>
using namespace std;

int main() {
    const int SIZE = 5;
    float readings[SIZE];
    cout << "Enter " << SIZE << " temperature readings: " << endl;
    for(int i=0; i<SIZE; i++) {
        cin >> readings[i];
    }
    cout << "You entered: ";
    for(int i=0; i<SIZE; i++) {
        cout << readings[i] << " ";
    }
    cout << endl;
    return 0;
}
