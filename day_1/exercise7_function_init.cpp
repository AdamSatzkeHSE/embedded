// Exercise 7: Write a function to initialize a device config
#include <iostream>
#include <cstring>
using namespace std;

struct DeviceConfig {
    char name[20];
    int id;
    float threshold;
};

DeviceConfig initDevice(const char* name, int id, float threshold){
    DeviceConfig d;
    strncpy(d.name,name,19);
    d.name[19]='\0';
    d.id=id;
    d.threshold=threshold;
    return d;
}

int main(){
    DeviceConfig devs[3];
    devs[0]=initDevice("Sensor1",1,2.5);
    devs[1]=initDevice("Sensor2",2,3.5);
    devs[2]=initDevice("Sensor3",3,4.5);
    for(int i=0;i<3;i++){
        cout<<devs[i].name<<" ID="<<devs[i].id<<" Threshold="<<devs[i].threshold<<endl;
    }
    return 0;
}
