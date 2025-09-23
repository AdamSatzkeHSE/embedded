// Exercise 5: Store device configuration in a struct
#include <iostream>
using namespace std;

struct DeviceConfig {
    char name[20];
    int id;
    float threshold;
};

int main() {
    DeviceConfig dev;
    cout << "Enter device name: ";
    cin >> dev.name;
    cout << "Enter device ID: ";
    cin >> dev.id;
    cout << "Enter threshold: ";
    cin >> dev.threshold;
    cout << "Device: " << dev.name << " ID=" << dev.id << " Threshold=" << dev.threshold << endl;
    return 0;
}
