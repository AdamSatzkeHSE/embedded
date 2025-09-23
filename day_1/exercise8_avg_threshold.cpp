// Exercise 8: Compute average threshold across devices
#include <iostream>
#include <cstring>
using namespace std;

struct DeviceConfig {
    char name[20];
    int id;
    float threshold;
};

float averageThreshold(DeviceConfig devs[], int n){
    float sum=0;
    for(int i=0;i<n;i++) sum+=devs[i].threshold;
    return sum/n;
}

int main(){
    DeviceConfig devs[3]={
        {"Sensor1",1,2.5},
        {"Sensor2",2,3.5},
        {"Sensor3",3,4.5}
    };
    cout<<"Average threshold="<<averageThreshold(devs,3)<<endl;
    return 0;
}
