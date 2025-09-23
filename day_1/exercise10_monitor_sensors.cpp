// Exercise 10: Combine everything — monitor multiple sensors
#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;

struct Sensor {
    char name[10];
    int readings[5];
    float average;
};

void readSensor(Sensor &s){
    float sum=0;
    for(int i=0;i<5;i++){
        s.readings[i]=rand()%100; // simulate reading
        sum+=s.readings[i];
    }
    s.average=sum/5;
}

int main(){
    srand(time(NULL));
    Sensor sensors[2]={{"Temp"},{ "Pressure"}};
    for(int i=0;i<2;i++){
        readSensor(sensors[i]);
    }
    for(int i=0;i<2;i++){
        cout<<sensors[i].name<<" avg="<<sensors[i].average<<" readings: ";
        for(int j=0;j<5;j++) cout<<sensors[i].readings[j]<<" ";
        cout<<endl;
    }
    return 0;
}
