// Exercise 2: Compute average of sensor readings
#include <iostream>
using namespace std;

int main() {
    const int SIZE = 5;
    float readings[SIZE];
    cout << "Enter " << SIZE << " temperature readings: " << endl;
    for(int i=0; i<SIZE; i++) {
        cin >> readings[i];
    }
    float sum=0;
    for(int i=0; i<SIZE; i++) {
        sum += readings[i];
    }
    cout << "Average temperature = " << sum/SIZE << endl;
    return 0;
}
