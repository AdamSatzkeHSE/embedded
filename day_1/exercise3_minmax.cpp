// Exercise 3: Find min and max sensor values
#include <iostream>
using namespace std;

int main() {
    const int SIZE = 10;
    float voltages[SIZE];
    cout << "Enter " << SIZE << " voltage readings: " << endl;
    for(int i=0; i<SIZE; i++) {
        cin >> voltages[i];
    }
    float minV=voltages[0], maxV=voltages[0];
    for(int i=1; i<SIZE; i++) {
        if(voltages[i]<minV) minV=voltages[i];
        if(voltages[i]>maxV) maxV=voltages[i];
    }
    cout << "Minimum=" << minV << ", Maximum=" << maxV << endl;
    return 0;
}
