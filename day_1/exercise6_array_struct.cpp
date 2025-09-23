// Exercise 6: Array of structs for multiple devices
#include <iostream>
using namespace std;

struct DeviceConfig {
    char name[20];
    int id;
    float threshold;
};

int main() {
    const int DEVICES=3;
    DeviceConfig devs[DEVICES];
    for(int i=0;i<DEVICES;i++){
        cout<<"Enter device "<<i+1<<" name: ";
        cin>>devs[i].name;
        cout<<"Enter id: ";
        cin>>devs[i].id;
        cout<<"Enter threshold: ";
        cin>>devs[i].threshold;
    }
    cout<<"Devices entered:\n";
    for(int i=0;i<DEVICES;i++){
        cout<<devs[i].name<<" ID="<<devs[i].id<<" Threshold="<<devs[i].threshold<<endl;
    }
    return 0;
}
