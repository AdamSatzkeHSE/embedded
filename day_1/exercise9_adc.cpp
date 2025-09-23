// Exercise 9: Simulate a simple ADC function
#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;

void readADC(int* buffer, int size){
    for(int i=0;i<size;i++){
        buffer[i]=rand()%1024; // simulate 10-bit ADC
    }
}

int main(){
    srand(time(NULL));
    const int SIZE=10;
    int readings[SIZE];
    readADC(readings,SIZE);
    cout<<"ADC Readings: ";
    for(int i=0;i<SIZE;i++){
        cout<<readings[i]<<" ";
    }
    cout<<endl;
    return 0;
}
