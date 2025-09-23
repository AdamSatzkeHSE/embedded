// Exercise 4: Simulate LED states
#include <iostream>
using namespace std;

int main() {
    const int LEDS = 8;
    int led[LEDS];
    cout << "Enter 8 LED states (1=on,0=off): " << endl;
    for(int i=0;i<LEDS;i++){
        cin>>led[i];
    }
    cout<<"LEDs ON: ";
    for(int i=0;i<LEDS;i++){
        if(led[i]==1) cout<<i<<" ";
    }
    cout<<endl;
    return 0;
}
